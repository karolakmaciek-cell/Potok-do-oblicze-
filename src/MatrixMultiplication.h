#pragma once
#include "Operation.h"

class MatrixMultiplication : public Operation {
public:
    MatrixMultiplication(std::shared_ptr<Matrix> a, std::shared_ptr<Matrix> b)
        : Operation("MatrixMultiplication", a, b) {
    }

    void execute() override;
};