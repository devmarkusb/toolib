#include "mb/toolib/math/graph.hpp"
#include "gtest/gtest.h"
#include <cmath>
#include <limits>

namespace {
using Axis = too::math::ChartAxis<double>;

auto makeUnit() {
    return too::math::Unit{ul::math::one, {{ul::math::one, "currency"}}};
}

void expectFiniteContainingAxis(double value) {
    const Axis axis{too::math::ChartAxisSetup{}, {"money", makeUnit()}, value, value};
    EXPECT_TRUE(std::isfinite(axis.get_tick_start_val()));
    EXPECT_TRUE(std::isfinite(axis.get_tick_end_val()));
    EXPECT_TRUE(std::isfinite(axis.get_tick_step_val()));
    EXPECT_LE(axis.get_tick_start_val(), value);
    EXPECT_GE(axis.get_tick_end_val(), value);
    EXPECT_LT(axis.get_tick_start_val(), axis.get_tick_end_val());
    EXPECT_GT(axis.get_tick_step_val(), 0.0);
    EXPECT_GT(axis.get_tick_count(), 0UL);
}
} // namespace

TEST(ChartAxisRangeRegression, constantLargeBalanceProducesFiniteContainingBounds) {
    const Axis axis{too::math::ChartAxisSetup{}, {"money", makeUnit()}, 1e16, 1e16};
    EXPECT_TRUE(std::isfinite(axis.get_tick_start_val()));
    EXPECT_TRUE(std::isfinite(axis.get_tick_end_val()));
    EXPECT_LE(axis.get_tick_start_val(), 1e16);
    EXPECT_GE(axis.get_tick_end_val(), 1e16);
    EXPECT_LT(axis.get_tick_start_val(), axis.get_tick_end_val());
    EXPECT_GT(axis.get_tick_step_val(), 0.0);
    EXPECT_GT(axis.get_tick_count(), 0UL);
}

TEST(ChartAxisRangeRegression, smallConstantBalancesKeepExistingBounds) {
    struct Example {
        double value;
        double lower;
        double upper;
    };

    for (const auto example :
         {Example{0, -1, 1}, Example{100, 99, 101}, Example{-100, -101, -99}, Example{1e6, 999999, 1000001}}) {
        SCOPED_TRACE(example.value);
        const Axis axis{too::math::ChartAxisSetup{}, {"money", makeUnit()}, example.value, example.value};
        EXPECT_DOUBLE_EQ(axis.get_tick_start_val(), example.lower);
        EXPECT_DOUBLE_EQ(axis.get_tick_end_val(), example.upper);
    }
}

TEST(ChartAxisRangeRegression, positiveAndNegativeLargeBalancesProduceFiniteContainingBounds) {
    for (const auto value : {1e16, -1e16, 1e24, -1e24, 1e300, -1e300}) {
        SCOPED_TRACE(value);
        EXPECT_NO_THROW(expectFiniteContainingAxis(value));
    }
}

TEST(ChartAxisRangeRegression, finiteNumericExtremesProduceFiniteContainingBounds) {
    const auto maximum = std::numeric_limits<double>::max();
    for (const auto value :
         {maximum, -maximum, std::nextafter(maximum, 0.0), -std::nextafter(maximum, 0.0), maximum / 2, -maximum / 2}) {
        SCOPED_TRACE(value);
        EXPECT_NO_THROW(expectFiniteContainingAxis(value));
    }
}

TEST(ChartAxisRangeRegression, nonFiniteBoundsAreRejected) {
    for (const auto value :
         {std::numeric_limits<double>::infinity(), -std::numeric_limits<double>::infinity(),
          std::numeric_limits<double>::quiet_NaN()}) {
        EXPECT_THROW((Axis{too::math::ChartAxisSetup{}, {"money", makeUnit()}, value, value}), std::exception);
    }
}
