#pragma once

#include <cstddef>
#include <string>
#include <vector>

class Entity {
public:
    virtual ~Entity() = default;
    virtual size_t rows() const = 0;
    virtual size_t cols() const = 0;
    virtual std::string type() const = 0;
};
