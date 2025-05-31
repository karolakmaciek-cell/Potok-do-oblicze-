#ifndef MATRIX_CALCULATOR_WINDOW_H
#define MATRIX_CALCULATOR_WINDOW_H

#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Text_Display.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Choice.H>

#include <string>
#include <vector>
#include <memory>

class Matrix;
class Pipeline;

class MatrixCalculatorWindow : public Fl_Window
{
public:
    Fl_Input *inputARows;
    Fl_Input *inputACols;
    Fl_Input *inputAValues;
    Fl_Button *btnLoadA;

    Fl_Input *inputBRows;
    Fl_Input *inputBCols;
    Fl_Input *inputBValues;
    Fl_Button *btnLoadB;

    Fl_Choice *operationChoice;
    Fl_Button *btnPerformOperation;

    Fl_Text_Display *outputDisplay;
    Fl_Text_Display *messageDisplay;
    Fl_Text_Buffer *outputBuffer;
    Fl_Text_Buffer *messageBuffer;

    MatrixCalculatorWindow(int w, int h, const char *title);
    ~MatrixCalculatorWindow();

    void updateMessage(const std::string &msg);
    void updateOutputDisplay(std::shared_ptr<Matrix> resultMatrix);

private:
    std::vector<double> parseVectorString(const std::string &str);
    std::string formatMatrixForDisplay(const Matrix &m);
};

#endif 