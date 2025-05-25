#pragma once
#include "Operation.h"

class MatrixAddition : public Operation {
public:
    MatrixAddition(std::shared_ptr<Matrix> a, std::shared_ptr<Matrix> b)
        : Operation("MatrixAddition", a, b) {
    }

    void execute() override;
};
