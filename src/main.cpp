#include <iostream>
#include <memory>
#include <thread>
#include <mutex>
#include <FL/Fl.H>

#include "Pipeline.h"
#include "MatrixCalculatorWindow.h"
#include "Matrix.h"

std::shared_ptr<Matrix> matrixA;
std::shared_ptr<Matrix> matrixB;
std::mutex matrixMutex;
std::mutex guiMutex;
std::unique_ptr<Pipeline> g_matrixTaskPipeline;

int main(int argc, char **argv)
{
    Fl::scheme("gtk+");

    std::cout << "Główny: Inicjalizowanie potoku..." << std::endl;
    unsigned int num_threads = std::max(1u, std::thread::hardware_concurrency() > 1 ? std::thread::hardware_concurrency() - 1 : 1u);
    g_matrixTaskPipeline = std::make_unique<Pipeline>(num_threads);
    g_matrixTaskPipeline->start();
    std::cout << "Główny: Potok uruchomiony z " << g_matrixTaskPipeline->getWorkerCount() << " wątkami." << std::endl;

    MatrixCalculatorWindow window(630, 480, "Potok do obliczeń na macierzach i wektorach");
    window.show(argc, argv);
    std::cout << "Główny: Okno FLTK wyświetlone." << std::endl;

    window.updateMessage("Witaj w kalkulatorze macierzy. Załaduj Macierz A i B, aby rozpocząć.");

    std::cout << "Główny: Wchodzenie do niestandardowej pętli zdarzeń FLTK (Fl::wait() + Fl::check())." << std::endl;
    while (window.shown())
    {
        Fl::wait(0.01);
        std::lock_guard<std::mutex> lock(guiMutex);
        Fl::check();
    }

    std::cout << "Główny: Pętla zdarzeń FLTK zakończona. Zatrzymywanie potoku..." << std::endl;
    g_matrixTaskPipeline->stop();
    std::cout << "Główny: Potok zatrzymany. Zamykanie programu." << std::endl;

    return 0;
}