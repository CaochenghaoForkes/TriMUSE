#include "properties/material/mechanics/irradiation_induced_strain/pyc/crp6_case12.hpp"

#include <cmath>

namespace trimuse
{

Crp6Case12PycIrradiationInducedStrain::Crp6Case12PycIrradiationInducedStrain(const ModelParameterMap& parameters)
    :
    initial_value_(std::get<double>(parameters.at("initial_value")))
{
}

VectorValue Crp6Case12PycIrradiationInducedStrain::evaluate(const PropertiesStatePoint& point) const
{
    VectorValue strain = point.previous_value ? std::get<VectorValue>(*point.previous_value) : VectorValue{initial_value_, initial_value_};
    const auto& previous_fluence = point.previous_values.at("assembly.fast_neutron_fluence");
    if (!previous_fluence)
    {
        return strain; // 初始化只填写初始线应变，不补算已有注量对应的历史
    }
    const double fluence = point.scalar("assembly.fast_neutron_fluence") / 1e25;
    const double old_fluence = std::get<double>(*previous_fluence) / 1e25;
    static constexpr double coefficients[2][4] = {{-2.13483e-2, 1.64999e-2, -3.80252e-3, 4.73765e-4}, {-1.83549e-2, -3.29740e-3, 5.47396e-3, -1.03249e-3}}; // 表 9.8 关联式 (f)，Case 12，径向/切向线应变对 x=Φ/1e25 的变化率
    for (int direction = 0; direction < 2; ++direction)
    {
        for (int order = 0; order < 4; ++order)
        {
            strain[direction] += coefficients[direction][order] * (std::pow(fluence, order + 1) - std::pow(old_fluence, order + 1)) / (order + 1); // 对本步注量区间解析积分，无百分数换算
        }
    }
    return strain;
}

}
