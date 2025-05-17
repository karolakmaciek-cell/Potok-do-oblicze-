#include "Matrix.h"

Matrix::Matrix(size_t rows, size_t cols, double initial_value):data(rows, std::vector<double>(cols, initial_value)){}

size_t Matrix::rows() const
{
    return data.size();
}

size_t Matrix::cols() const{
    return data.empty() ? 0 : data[0].size();
}

std::string Matrix::type() const{
    return "Matrix";
}

void Matrix::set(size_t row, size_t col, double value)
{
    if (row >= rows() || col >= cols())
    {
        throw std::out_of_range("Index out of range");
    }
    data[row][col] = value; 
}

double Matrix::get(size_t row, size_t col)
{
    if (row >= rows() || col >= cols())
    {
        throw std::out_of_range("Index out of range");
    }
    return data[row][col];
}

void Matrix::setFromVector(size_t rows, size_t cols, const std::vector<double> &values) 
{
    if (values.size() != rows * cols)
    {
        throw std::invalid_argument("Number of values does not match matrix dimensions");
    }

    data.clear();
    data.resize(rows);
    for (size_t i = 0; i < rows; ++i)
    {
        data[i].resize(cols);
        for (size_t j = 0; j < cols; ++j)
        {
            data[i][j] = values[i * cols + j];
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