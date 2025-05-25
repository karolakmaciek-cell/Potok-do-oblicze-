#pragma once
#include "Operation.h"

class MatrixTranspose : public Operation {
public:
    MatrixTranspose(std::shared_ptr<Matrix> a)
        : Operation("Transpose", a) {
    }
    void execute() override;
};
