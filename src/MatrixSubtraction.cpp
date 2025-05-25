#include "MatrixSubtraction.h"
#include <stdexcept>

void MatrixSubtraction::execute() {
    if (!input1 || !input2)
        throw std::invalid_argument("Both input matrices are required");

    if (input1->rows() != input2->rows() || input1->cols() != input2->cols())
        throw std::invalid_argument("Matrix dimensions must match for subtraction");

    size_t r = input1->rows(), c = input1->cols();
    result = std::make_shared<Matrix>(r, c);

    for (size_t i = 0; i < r; ++i)
        for (size_t j = 0; j < c; ++j)
            result->set(i, j, input1->get(i, j) - input2->get(i, j));
}
