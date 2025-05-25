#include <gtest/gtest.h>
#include <memory>
#include "../src/MatrixTranspose.h"
#include "../src/Matrix.h"

TEST(MatrixTransposeTest, BasicTranspose) {
    auto A = std::make_shared<Matrix>(2, 3);
    A->set(0, 0, 1); A->set(0, 1, 2); A->set(0, 2, 3);
    A->set(1, 0, 4); A->set(1, 1, 5); A->set(1, 2, 6);

    MatrixTranspose transpose(A);
    transpose.execute();
    auto result = transpose.getResult();

    ASSERT_EQ(result->rows(), 3);
    ASSERT_EQ(result->cols(), 2);

    EXPECT_EQ(result->get(0, 0), 1);
    EXPECT_EQ(result->get(0, 1), 4);
    EXPECT_EQ(result->get(1, 0), 2);
    EXPECT_EQ(result->get(1, 1), 5);
    EXPECT_EQ(result->get(2, 0), 3);
    EXPECT_EQ(result->get(2, 1), 6);
}

TEST(MatrixTransposeTest, NullInputThrows) {
    std::shared_ptr<Matrix> A = nullptr;
    MatrixTranspose transpose(A);
    EXPECT_THROW(transpose.execute(), std::invalid_argument);
}
