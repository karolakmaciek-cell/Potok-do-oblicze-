#include "Matrix.h"
#include <iostream> 
#include <stdexcept> 

Matrix::Matrix(size_t rows_val, size_t cols_val, double initial_value)
    : data(rows_val, std::vector<double>(cols_val, initial_value)) {}

size_t Matrix::rows() const
{
    return data.size();
}

size_t Matrix::cols() const
{
    return data.empty() ? 0 : data[0].size();
}

std::string Matrix::type() const
{
    return "Matrix";
}

void Matrix::set(size_t row, size_t col, double value)
{
    if (row >= rows() || col >= cols())
    {
        throw std::out_of_range("Matrix::set - Index out of range");
    }
    data[row][col] = value;
}

double Matrix::get(size_t row, size_t col) const
{ 
    if (row >= rows() || col >= cols())
    {
        throw std::out_of_range("Matrix::get - Index out of range");
    }
    return data[row][col];
}

void Matrix::setFromVector(size_t rows_new, size_t cols_new, const std::vector<double> &values)
{
    if (values.size() != rows_new * cols_new)
    {
        throw std::invalid_argument("Matrix::setFromVector - Number of values does not match matrix dimensions");
    }

    data.clear();
    data.resize(rows_new);
    for (size_t i = 0; i < rows_new; ++i)
    {
        data[i].resize(cols_new);
        for (size_t j = 0; j < cols_new; ++j)
        {
            data[i][j] = values[i * cols_new + j];
        }
    }
}

void Matrix::print() const
{ 
    for (const auto &row : data)
    {
        std::cout << "[ ";
        for (const auto &val : row)
        {
            std::cout << val << " ";
        }
        std::cout << "]\n";
    }
}