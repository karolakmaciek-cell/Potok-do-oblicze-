#pragma once
#include <string>
#include <memory>
#include "Matrix.h"

class Operation {
protected:
    std::string name;
    std::shared_ptr<Matrix> input1;
    std::shared_ptr<Matrix> input2;
    std::shared_ptr<Matrix> result;

public:
    Operation(std::string name,
        std::shared_ptr<Matrix> in1,
        std::shared_ptr<Matrix> in2 = nullptr)
        : name(std::move(name)), input1(std::move(in1)), input2(std::move(in2)) {
    }

    virtual ~Operation() = default;
    virtual void execute() = 0;

    const std::string& getName() const { return name; }
    std::shared_ptr<Matrix> getResult() const { return result; }
};