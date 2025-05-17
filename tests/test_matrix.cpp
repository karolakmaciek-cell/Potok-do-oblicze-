#include "../src/Matrix.h"
#include <gtest/gtest.h>

TEST(MatrixTest, ConstructorAndAccessors)
{
    Matrix m(3, 4, 7.0);

    EXPECT_EQ(m.rows(), 3);
    EXPECT_EQ(m.cols(), 4);
    EXPECT_EQ(m.type(), "Matrix");

    for (size_t i = 0; i < m.rows(); ++i)
    {
        for (size_t j = 0; j < m.cols(); ++j)
        {
            EXPECT_DOUBLE_EQ(m.get(i, j), 7.0);
        }
    }
}

TEST(MatrixTest, SetAndGet)
{
    Matrix m(2, 2);
    m.set(0, 0, 3.14);
    m.set(1, 1, 2.71);

    EXPECT_DOUBLE_EQ(m.get(0, 0), 3.14);
    EXPECT_DOUBLE_EQ(m.get(1, 1), 2.71);
}

TEST(MatrixTest, OutOfRange)
{
    Matrix m(2, 2);

    EXPECT_THROW(m.set(5, 0, 1.0), std::out_of_range);
    EXPECT_THROW(m.get(0, 5), std::out_of_range);
}

TEST(MatrixTest, SetFromVectorSuccess)
{
    Matrix m;
    std::vector<double> values = {1, 2, 3, 4, 5, 6};
    m.setFromVector(2, 3, values);

    EXPECT_EQ(m.rows(), 2);
    EXPECT_EQ(m.cols(), 3);
    EXPECT_DOUBLE_EQ(m.get(1, 2), 6.0);
}


TEST(MatrixTest, SetFromVectorInvalidSize)
{
    Matrix m;
    std::vector<double> bad_values = {1, 2, 3};

    EXPECT_THROW(m.setFromVector(2, 2, bad_values), std::invalid_argument);
}
