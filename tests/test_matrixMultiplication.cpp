#include <gtest/gtest.h>
#include <memory>
#include "../src/MatrixMultiplication.h"
#include "../src/Matrix.h" 

TEST(MatrixMultiplicationTest, BasicMultiplication) {
    auto A = std::make_shared<Matrix>(2, 3);
    auto B = std::make_shared<Matrix>(3, 2);

    A->set(0, 0, 1); A->set(0, 1, 2); A->set(0, 2, 3);
    A->set(1, 0, 4); A->set(1, 1, 5); A->set(1, 2, 6);

    B->set(0, 0, 7);  B->set(0, 1, 8);
    B->set(1, 0, 9);  B->set(1, 1, 10);
    B->set(2, 0, 11); B->set(2, 1, 12);

    MatrixMultiplication multiply(A, B);
    multiply.execute();
    auto result = multiply.getResult();

    ASSERT_EQ(result->rows(), 2);
    ASSERT_EQ(result->cols(), 2);

    EXPECT_EQ(result->get(0, 0), 58);
    EXPECT_EQ(result->get(0, 1), 64);
    EXPECT_EQ(result->get(1, 0), 139);
    EXPECT_EQ(result->get(1, 1), 154);
}

TEST(MatrixMultiplicationTest, MismatchedDimensions) {
    auto A = std::make_shared<Matrix>(2, 2);
    auto B = std::make_shared<Matrix>(3, 2);
    MatrixMultiplication multiply(A, B);
    EXPECT_THROW(multiply.execute(), std::invalid_argument);
}

TEST(MatrixMultiplicationTest, NullInputThrows) {
    std::shared_ptr<Matrix> A = std::make_shared<Matrix>(2, 2);
    std::shared_ptr<Matrix> B = nullptr;

    MatrixMultiplication multiply(A, B);
    EXPECT_THROW(multiply.execute(), std::invalid_argument);
}
