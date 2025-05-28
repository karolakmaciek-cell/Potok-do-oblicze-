#include <iostream>
#include <memory>
#include <thread>
#include <chrono>

#include "Matrix.h"
#include "MatrixSubtraction.h"
#include "Pipeline.h"

// Helper class to access protected members
    class AccessibleSubtraction : public MatrixSubtraction {
    public:
        using MatrixSubtraction::MatrixSubtraction;  // dziedziczymy konstruktory z klasy bazowej
        using MatrixSubtraction::input1;
        using MatrixSubtraction::input2;
        using MatrixSubtraction::getResult;
    };

int main() {
    Matrix A(2, 2);
    A.setFromVector(2, 2, { 1, 2, 3, 4 });

    Matrix B(2, 2);
    B.setFromVector(2, 2, { 4, 3, 2, 1 });

    auto op = std::make_shared<AccessibleSubtraction>("Subtraction", nullptr, nullptr);
    op->input1 = std::make_shared<Matrix>(A);
    op->input2 = std::make_shared<Matrix>(B);

    Pipeline pipeline(2);
    pipeline.start();
    pipeline.addTask(op);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    std::cout << "Wynik:\n";
    op->getResult()->print();

    pipeline.stop();
    return 0;
}