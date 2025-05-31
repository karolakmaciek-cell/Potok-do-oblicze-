#include "MatrixAddition.h"
#include <stdexcept>
#include <iostream> 

void MatrixAddition::execute()
{
    
    if (!input1 || !input2)
    {
        throw std::invalid_argument("MatrixAddition: Both input matrices are required");
    }
    if (input1->rows() != input2->rows() || input1->cols() != input2->cols())
    {
        throw std::invalid_argument("MatrixAddition: Matrix dimensions must match for addition");
    }

  
    size_t r = input1->rows();
    size_t c = input1->cols();
    result = std::make_shared<Matrix>(r, c);

    for (size_t i = 0; i < r; ++i)
    {
        for (size_t j = 0; j < c; ++j)
        {
            result->set(i, j, input1->get(i, j) + input2->get(i, j));
        }
    }
}