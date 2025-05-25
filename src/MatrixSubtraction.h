#pragma once

#include "Matrix.h"
#include "Operation.h"
#include <stdexcept>

class MatrixSubtraction : public Operation {
public:
    MatrixSubtraction(std::shared_ptr<Matrix> a, std::shared_ptr<Matrix> b)
        : Operation("Subtraction", a, b) {
    }

    void execute() override;
};

