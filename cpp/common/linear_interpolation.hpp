#pragma once

#include <cstddef>
#include <vector>

#include "common/state_value.hpp"

namespace trimuse
{

class LinearInterpolator
{
public:
    // 默认在表外保持端点值；extrapolate=true 时用两端相邻数据点线性外推
    static double evaluate(const std::vector<double>& coordinates, const std::vector<double>& values, double coordinate, bool extrapolate = false);
    static StateValue evaluate(const std::vector<double>& coordinates, const std::vector<StateValue>& values, double coordinate, bool extrapolate = false);

private:
    struct Interval
    {
        std::size_t lower;
        std::size_t upper;
        double fraction;
    };

    static Interval find_interval(const std::vector<double>& coordinates, double coordinate, bool extrapolate);
    static StateValue interpolate(const StateValue& left, const StateValue& right, double fraction);
};

}
