#include "MatrixMultiplication.h"
#include <stdexcept>

void MatrixMultiplication::execute() {
    if (!input1 || !input2)
        throw std::invalid_argument("Both input matrices are required");

    if (input1->cols() != input2->rows())
        throw std::invalid_argument("Invalid dimensions for matrix multiplication");

    size_t r = input1->rows(), c = input2->cols(), k = input1->cols();
    result = std::make_shared<Matrix>(r, c);

    for (size_t i = 0; i < r; ++i)
        for (size_t j = 0; j < c; ++j) {
            double sum = 0;
            for (size_t x = 0; x < k; ++x)
                sum += input1->get(i, x) * input2->get(x, j);
            result->set(i, j, sum);
        }
}