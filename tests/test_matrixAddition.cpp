#include <gtest/gtest.h>
#include "../src/Matrix.h"
#include "../src/MatrixAddition.h"

TEST(MatrixAdditionTest, BasicAddition) {
    auto A = std::make_shared<Matrix>(2, 2);
    auto B = std::make_shared<Matrix>(2, 2);

    A->set(0, 0, 1); A->set(0, 1, 2);
    A->set(1, 0, 3); A->set(1, 1, 4);

    B->set(0, 0, 5); B->set(0, 1, 6);
    B->set(1, 0, 7); B->set(1, 1, 8);

    MatrixAddition add(A, B);
    add.execute();
    auto result = add.getResult();

    EXPECT_EQ(result->get(0, 0), 6);
    EXPECT_EQ(result->get(0, 1), 8);
    EXPECT_EQ(result->get(1, 0), 10);
    EXPECT_EQ(result->get(1, 1), 12);
}

TEST(MatrixAdditionTest, MismatchedDimensions) {
    auto A = std::make_shared<Matrix>(2, 3);
    auto B = std::make_shared<Matrix>(3, 2);

    MatrixAddition add(A, B);
    EXPECT_THROW(add.execute(), std::invalid_argument);
}

TEST(MatrixAdditionTest, NullInputThrows) {
    std::shared_ptr<Matrix> A = std::make_shared<Matrix>(2, 2);
    std::shared_ptr<Matrix> B = nullptr;

    MatrixAddition add(A, B);
    EXPECT_THROW(add.execute(), std::invalid_argument);
}