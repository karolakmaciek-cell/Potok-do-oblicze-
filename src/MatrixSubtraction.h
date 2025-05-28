#pragma once

#include "Matrix.h"
#include "Operation.h"
#include <stdexcept>

class MatrixSubtraction : public Operation {
public:
    MatrixSubtraction(std::shared_ptr<Matrix> a, std::shared_ptr<Matrix> b)
        : Operation("Subtraction", a, b) {
    }
    MatrixSubtraction(const std::string& name,
        std::shared_ptr<Matrix> in1,
        std::shared_ptr<Matrix> in2)
        : Operation(name, std::move(in1), std::move(in2)) {
    }
    void execute() override;
};

