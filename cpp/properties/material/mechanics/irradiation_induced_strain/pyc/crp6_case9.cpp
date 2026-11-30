#include "properties/material/mechanics/irradiation_induced_strain/pyc/crp6_case9.hpp"

#include <algorithm>
#include <cmath>

namespace trimuse
{

Crp6Case9PycIrradiationInducedStrain::Crp6Case9PycIrradiationInducedStrain(const ModelParameterMap& parameters)
    :
    initial_value_(std::get<double>(parameters.at("initial_value")))
{
}

VectorValue Crp6Case9PycIrradiationInducedStrain::evaluate(const PropertiesStatePoint& point) const
{
    VectorValue strain = point.previous_value ? std::get<VectorValue>(*point.previous_value) : VectorValue{initial_value_, initial_value_};
    const auto& previous_fluence = point.previous_values.at("assembly.fast_neutron_fluence");
    if (!previous_fluence)
    {
        return strain; // 初始化只填写初始线应变，不补算已有注量对应的历史
    }
    const double fluence = point.scalar("assembly.fast_neutron_fluence") / 1e25;
    const double old_fluence = std::get<double>(*previous_fluence) / 1e25;
    constexpr double transition = 6.08;
    const double polynomial_end = std::min(fluence, transition);
    const double polynomial_begin = std::min(old_fluence, transition);
    const double constant_interval = std::max(fluence - transition, 0.0) - std::max(old_fluence - transition, 0.0);
    static constexpr double coefficients[2][6] = {{-1.43234e-1, 2.62692e-1, -1.74247e-1, 5.67549e-2, -8.36313e-3, 4.52013e-4}, {-3.24737e-2, 9.07826e-3, -2.10029e-3, 1.30457e-4, 0.0, 0.0}}; // 表 9.8 关联式 (e)，x < 6.08 时的径向/切向线应变率
    static constexpr double constant_rates[2] = {0.0954, -0.0249}; // x > 6.08 时的恒定线应变率
    for (int direction = 0; direction < 2; ++direction)
    {
        for (int order = 0; order < 6; ++order)
        {
            strain[direction] += coefficients[direction][order] * (std::pow(polynomial_end, order + 1) - std::pow(polynomial_begin, order + 1)) / (order + 1); // 仅积分分段点之前的注量区间
        }
        strain[direction] += constant_rates[direction] * constant_interval; // 跨过分段点时，再加上之后的恒定应变率贡献
    }
    return strain;
}

}
