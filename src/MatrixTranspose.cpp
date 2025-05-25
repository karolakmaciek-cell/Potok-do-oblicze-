#include "MatrixTranspose.h"
#include <stdexcept>

void MatrixTranspose::execute() {
    if (!input1)
        throw std::invalid_argument("Input matrix is required");

    size_t r = input1->rows(), c = input1->cols();
    result = std::make_shared<Matrix>(c, r); 

    for (size_t i = 0; i < r; ++i)
        for (size_t j = 0; j < c; ++j)
            result->set(j, i, input1->get(i, j)); 
}
