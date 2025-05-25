#include <gtest/gtest.h>
#include <memory>
#include "../src/MatrixSubtraction.h"
#include "../src/Matrix.h"

TEST(MatrixSubtractionTest, BasicSubtraction) {
    auto A = std::make_shared<Matrix>(2, 2);
    auto B = std::make_shared<Matrix>(2, 2);

    A->set(0, 0, 5); A->set(0, 1, 7);
    A->set(1, 0, 9); A->set(1, 1, 11);

    B->set(0, 0, 1); B->set(0, 1, 2);
    B->set(1, 0, 3); B->set(1, 1, 4);

    MatrixSubtraction subtract(A, B);
    subtract.execute();
    auto result = subtract.getResult();

    ASSERT_EQ(result->rows(), 2);
    ASSERT_EQ(result->cols(), 2);

    EXPECT_EQ(result->get(0, 0), 4);
    EXPECT_EQ(result->get(0, 1), 5);
    EXPECT_EQ(result->get(1, 0), 6);
    EXPECT_EQ(result->get(1, 1), 7);
}

TEST(MatrixSubtractionTest, MismatchedDimensions) {
    auto A = std::make_shared<Matrix>(2, 2);
    auto B = std::make_shared<Matrix>(3, 2);
    MatrixSubtraction subtract(A, B);
    EXPECT_THROW(subtract.execute(), std::invalid_argument);
}

TEST(MatrixSubtractionTest, NullInputThrows) {
    std::shared_ptr<Matrix> A = std::make_shared<Matrix>(2, 2);
    std::shared_ptr<Matrix> B = nullptr;

    MatrixSubtraction subtract(A, B);
    EXPECT_THROW(subtract.execute(), std::invalid_argument);
}
