#include "MatrixCalculatorWindow.h"

#include <iostream>

#include "Pipeline.h"
#include "Matrix.h"
#include "Operation.h"
#include "MatrixAddition.h"
#include "MatrixMultiplication.h"
#include "MatrixSubtraction.h"
#include "MatrixTranspose.h"

#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Group.H>
#include <FL/fl_ask.H> 

#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <iomanip>
#include <mutex>

extern std::shared_ptr<Matrix> matrixA;
extern std::shared_ptr<Matrix> matrixB;
extern std::mutex matrixMutex;
extern std::mutex guiMutex;
extern std::unique_ptr<Pipeline> g_matrixTaskPipeline;

std::vector<double> MatrixCalculatorWindow::parseVectorString(const std::string &str)
{
    std::vector<double> values;
    std::stringstream ss(str);
    std::string segment;
    while (std::getline(ss, segment, ','))
    {
        segment.erase(segment.begin(), std::find_if(segment.begin(), segment.end(), [](unsigned char ch)
                                                    { return !std::isspace(ch); }));
        segment.erase(std::find_if(segment.rbegin(), segment.rend(), [](unsigned char ch)
                                   { return !std::isspace(ch); })
                          .base(),
                      segment.end());

        if (!segment.empty())
        {
            try
            {
                values.push_back(std::stod(segment));
            }
            catch (const std::exception &e)
            {
                throw std::invalid_argument("Nieprawidłowa wartość w wejściu: '" + segment + "' - " + e.what());
            }
        }
    }
    return values;
}

std::string MatrixCalculatorWindow::formatMatrixForDisplay(const Matrix &m)
{
    std::stringstream ss;

    if (m.rows() == 0 || m.cols() == 0)
    {
        ss << "[]";
        return ss.str();
    }

    int max_width = 0;
    for (size_t i = 0; i < m.rows(); ++i)
    {
        for (size_t j = 0; j < m.cols(); ++j)
        {
            std::stringstream temp_ss;
            temp_ss << std::fixed << std::setprecision(2) << m.get(i, j);
            if (static_cast<int>(temp_ss.str().length()) > max_width)
            {
                max_width = static_cast<int>(temp_ss.str().length());
            }
        }
    }
    if (max_width < 5)
        max_width = 5;

    for (size_t i = 0; i < m.rows(); ++i)
    {
        ss << "[ ";
        for (size_t j = 0; j < m.cols(); ++j)
        {
            ss << std::fixed << std::setprecision(2) << std::setw(max_width) << m.get(i, j);
            if (j < m.cols() - 1)
            {
                ss << " ";
            }
        }
        ss << " ]\n";
    }
    return ss.str();
}

void MatrixCalculatorWindow::updateMessage(const std::string &msg)
{
    std::lock_guard<std::mutex> lock(guiMutex);

    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss_time;
    ss_time << std::put_time(std::localtime(&in_time_t), "[%H:%M:%S] ");

    std::string full_msg = ss_time.str() + msg + "\n";
    std::cout << "Komunikat (wątek UI): " << full_msg; 

    if (this->messageBuffer && this->messageDisplay)
    {
        this->messageBuffer->append(full_msg.c_str());
        this->messageDisplay->scroll(this->messageBuffer->length(), 0);
        this->messageDisplay->redraw();
    }
    else
    {
        std::cerr << "BŁĄD: Nie można zaktualizować komunikatu, bufor/wyświetlacz okna jest nullptr!" << std::endl;
    }
}

void MatrixCalculatorWindow::updateOutputDisplay(std::shared_ptr<Matrix> resultMatrix)
{
    if (!resultMatrix)
    {
        std::cerr << "BŁĄD: updateOutputDisplay - Otrzymano nullptr dla macierzy wynikowej!" << std::endl;
        updateMessage("Błąd: Nie można wyświetlić wyniku, macierz jest pusta.");
        return;
    }

    std::lock_guard<std::mutex> lock(guiMutex);

    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss_full_output;
    ss_full_output << std::put_time(std::localtime(&in_time_t), "[%Y-%m-%d %H:%M:%S]\n");
    ss_full_output << "--- Wynik operacji (Macierz A) ---\n";

    ss_full_output << this->formatMatrixForDisplay(*resultMatrix);
    ss_full_output << "-----------------------------------\n\n";

    if (this->outputBuffer && this->outputDisplay && resultMatrix)
    {
        this->outputBuffer->append(ss_full_output.str().c_str());
        this->outputDisplay->scroll(this->outputBuffer->length(), 0);
        this->outputDisplay->redraw();
        std::cout << ss_full_output.str();
    }
    else
    {
        std::cerr << "BŁĄD: Nie można zaktualizować wyświetlacza wyników, bufor/wyświetlacz okna lub macierz jest nullptr!" << std::endl;
    }
}

MatrixCalculatorWindow::MatrixCalculatorWindow(int w, int h, const char *title)
    : Fl_Window(w, h, title)
{
    outputBuffer = new Fl_Text_Buffer();
    messageBuffer = new Fl_Text_Buffer();

    begin();

    Fl_Group *groupA = new Fl_Group(10, 10, 300, 150, "Macierz A (Główna)");
    groupA->box(FL_ENGRAVED_FRAME);
    groupA->align(FL_ALIGN_TOP | FL_ALIGN_LEFT);
    groupA->begin();
    new Fl_Box(20, 30, 50, 25, "Wiersze:");
    inputARows = new Fl_Input(70, 30, 50, 25);
    inputARows->value("2");
    new Fl_Box(130, 30, 50, 25, "Kolumny:");
    inputACols = new Fl_Input(180, 30, 50, 25);
    inputACols->value("2");
    new Fl_Box(20, 53, 40, 25, "Wartości:"); 
    inputAValues = new Fl_Input(70, 60, 220, 25, "oddzielone przecinkami");
    inputAValues->value("1,2,3,4");
    btnLoadA = new Fl_Button(100, 100, 100, 30, "Załaduj Macierz A");
    btnLoadA->callback([](Fl_Widget *w, void *user_data)
                       {
        MatrixCalculatorWindow *window = static_cast<MatrixCalculatorWindow *>(user_data);
        std::string rows_str = window->inputARows->value();
        std::string cols_str = window->inputACols->value();
        std::string values_str = window->inputAValues->value();

        window->updateMessage("Ładowanie Macierzy A rozpoczęto w tle...");

        g_matrixTaskPipeline->addTask([window, rows_str, cols_str, values_str]() {
            try {
                size_t rows = std::stoul(rows_str);
                size_t cols = std::stoul(cols_str);
                std::vector<double> values = window->parseVectorString(values_str);

                std::shared_ptr<Matrix> newMatrixA = std::make_shared<Matrix>();
                newMatrixA->setFromVector(rows, cols, values);

                std::lock_guard<std::mutex> lock(matrixMutex);
                matrixA = newMatrixA;

                window->updateMessage("Macierz A załadowana pomyślnie. To teraz Twoja główna macierz wynikowa.");
                if (matrixA) {
                    window->updateOutputDisplay(matrixA);
                } else {
                    std::cerr << "BŁĄD WEWNĘTRZNY: Macierz A jest nullptr po załadowaniu w zadaniu potoku!" << std::endl;
                    window->updateMessage("Błąd wewnętrzny: Macierz A jest nullptr po załadowaniu!");

                }
            } catch (const std::exception& e) {
                window->updateMessage(std::string("Błąd podczas ładowania Macierzy A: ") + e.what());
            } catch (...) {
                window->updateMessage("Nieznany błąd podczas ładowania Macierzy A.");
            }
        }); },
                       this);
    groupA->end();

    Fl_Group *groupB = new Fl_Group(320, 10, 300, 150, "Macierz B (Pomocnicza)");
    groupB->box(FL_ENGRAVED_FRAME);
    groupB->align(FL_ALIGN_TOP | FL_ALIGN_LEFT);
    groupB->begin();
    new Fl_Box(330, 30, 50, 25, "Wiersze:");
    inputBRows = new Fl_Input(380, 30, 50, 25);
    inputBRows->value("2");
    new Fl_Box(440, 30, 50, 25, "Kolumny:");
    inputBCols = new Fl_Input(490, 30, 50, 25);
    inputBCols->value("2");
    new Fl_Box(330, 53, 50, 25, "Wartości:"); // Zachowano Twoje zmiany w położeniu
    inputBValues = new Fl_Input(380, 60, 220, 25, "oddzielone przecinkami");
    inputBValues->value("5,6,7,8");
    btnLoadB = new Fl_Button(410, 100, 100, 30, "Załaduj Macierz B");
    btnLoadB->callback([](Fl_Widget *w, void *user_data)
                       {
            MatrixCalculatorWindow* window = static_cast<MatrixCalculatorWindow*>(user_data);
            std::string rows_str = window->inputBRows->value();
            std::string cols_str = window->inputBCols->value();
            std::string values_str = window->inputBValues->value();

            window->updateMessage("Ładowanie Macierzy B rozpoczęto w tle...");

            g_matrixTaskPipeline->addTask([window, rows_str, cols_str, values_str]() {
                try {
                    size_t rows = std::stoul(rows_str);
                    size_t cols = std::stoul(cols_str);
                    std::vector<double> values = window->parseVectorString(values_str);

                    std::shared_ptr<Matrix> newMatrixB = std::make_shared<Matrix>();
                    newMatrixB->setFromVector(rows, cols, values);

                    std::lock_guard<std::mutex> lock(matrixMutex);
                    matrixB = newMatrixB;

                    window->updateMessage("Macierz B załadowana pomyślnie. Może być użyta w operacjach.");
                } catch (const std::exception& e) {
                    window->updateMessage(std::string("Błąd podczas ładowania Macierzy B: ") + e.what());
                } catch (...) {
                    window->updateMessage("Nieznany błąd podczas ładowania Macierzy B.");
                }
            }); }, this);
    groupB->end();

    operationChoice = new Fl_Choice(60, 170, 150, 30, "Wybierz Operację:");
    operationChoice->add("Dodawanie (A + B)");
    operationChoice->add("Odejmowanie (A - B)");
    operationChoice->add("Mnożenie (A * B)");
    operationChoice->add("Transpozycja (A')");
    operationChoice->value(0);

    btnPerformOperation = new Fl_Button(215, 170, 180, 30, "Wykonaj Operację");
    btnPerformOperation->callback([](Fl_Widget *w, void *user_data)
                                  {
        MatrixCalculatorWindow* window = static_cast<MatrixCalculatorWindow*>(user_data);

        {
            std::lock_guard<std::mutex> lock(matrixMutex);
            if (!matrixA) {
                window->updateMessage("Błąd: Macierz A musi być załadowana przed wykonaniem operacji.");
                return;
            }
        }

        int op_idx = window->operationChoice->value();
        window->updateMessage("Operacja rozpoczęta w tle...");

        std::shared_ptr<Matrix> current_matrixA_copy;
        std::shared_ptr<Matrix> current_matrixB_copy;
        {
            std::lock_guard<std::mutex> lock(matrixMutex);
            current_matrixA_copy = matrixA;
            current_matrixB_copy = matrixB;
        }

        g_matrixTaskPipeline->addTask([window, op_idx, current_matrixA_copy, current_matrixB_copy]() {
            try {
                std::shared_ptr<Matrix> result = nullptr;
                std::shared_ptr<Operation> op;

                if (!current_matrixA_copy) {
                    throw std::runtime_error("Macierz A nie jest załadowana (powinna być sprawdzona wcześniej).");
                }

                switch (op_idx) {
                    case 0: 
                        if (!current_matrixB_copy) throw std::runtime_error("Macierz B musi być załadowana dla dodawania.");
                        op = std::make_shared<MatrixAddition>(current_matrixA_copy, current_matrixB_copy);
                        break;
                    case 1: 
                        if (!current_matrixB_copy) throw std::runtime_error("Macierz B musi być załadowana dla odejmowania.");
                        op = std::make_shared<MatrixSubtraction>(current_matrixA_copy, current_matrixB_copy);
                        break;
                    case 2:
                        if (!current_matrixB_copy) throw std::runtime_error("Macierz B musi być załadowana dla mnożenia.");
                        op = std::make_shared<MatrixMultiplication>(current_matrixA_copy, current_matrixB_copy);
                        break;
                    case 3: 
                        op = std::make_shared<MatrixTranspose>(current_matrixA_copy);
                        break;
                    default:
                        throw std::runtime_error("Nieznana operacja.");
                }

                op->execute();
                result = op->getResult();

                {
                    std::lock_guard<std::mutex> lock(matrixMutex);
                    matrixA = result;
                }

                window->updateMessage("Operacja zakończona sukcesem. Wynik jest teraz Macierzą A.");
                if (matrixA) {
                    window->updateOutputDisplay(matrixA);
                } else {
                    std::cerr << "BŁĄD WEWNĘTRZNY: Wynikowa Macierz A jest nullptr po operacji!" << std::endl;
                    window->updateMessage("Błąd wewnętrzny: Wynikowa Macierz A jest nullptr po operacji!");
                }

            } catch (const std::exception& e) {
                window->updateMessage(std::string("Błąd podczas wykonywania operacji: ") + e.what());
            } catch (...) {
                window->updateMessage("Nieznany błąd podczas wykonywania operacji.");
            }
        }); }, this);

    new Fl_Box(10, 210, 100, 25, "Aktualny Wynik (Macierz A):");
    outputDisplay = new Fl_Text_Display(10, 235, 610, 150);
    outputDisplay->buffer(outputBuffer);
    outputDisplay->box(FL_DOWN_BOX);
    outputDisplay->textfont(FL_HELVETICA);
    outputDisplay->textsize(14);

    new Fl_Box(10, 395, 100, 25, "Status/Komunikaty:");
    messageDisplay = new Fl_Text_Display(10, 420, 610, 50);
    messageDisplay->buffer(messageBuffer);
    messageDisplay->box(FL_DOWN_BOX);
    messageDisplay->textfont(FL_HELVETICA);

    end();
    resizable(this);
}

MatrixCalculatorWindow::~MatrixCalculatorWindow()
{
    delete outputBuffer;
    delete messageBuffer;
}