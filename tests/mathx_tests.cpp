#include "mathx.h"
#include <array>
#include <gtest/gtest.h>

TEST(MathxSumTest, ReturnsZeroForEmptyInput)
{
    constexpr std::array<int, 0> values {};
    EXPECT_EQ(mathx::sum(values), 0);
}

TEST(MathxSumTest, AccumulatesAllValues)
{
    constexpr std::array<int, 5> values { 1, 2, 3, 4, 5 };
    EXPECT_EQ(mathx::sum(values), 15);
}
