#pragma once

#include "Entity.h"
#include <vector>
#include <string>
#include <stdexcept>
#include "iostream"

class Matrix : public Entity
{
private:
    std::vector<std::vector<double>> data;

public:
    Matrix() = default;

    Matrix(size_t rows, size_t cols, double initial_value = 0.0);

    size_t rows() const override;
    size_t cols() const override;
    std::string type() const override;
    void set(size_t row, size_t col, double value);
    double get(size_t row, size_t col);
    void setFromVector(size_t rows, size_t cols, const std::vector<double> &values);
    void print() const;
};
