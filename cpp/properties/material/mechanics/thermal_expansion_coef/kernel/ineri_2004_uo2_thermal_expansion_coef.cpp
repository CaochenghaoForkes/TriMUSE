#include "properties/material/mechanics/thermal_expansion_coef/kernel/ineri_2004_uo2_thermal_expansion_coef.hpp"

#include <array>

namespace trimuse
{

Ineri2004Uo2ThermalExpansionCoef::Ineri2004Uo2ThermalExpansionCoef(const ModelParameterMap&)
{
}

VectorValue Ineri2004Uo2ThermalExpansionCoef::evaluate(const PropertiesStatePoint& point) const
{
    constexpr std::array<double, 4> low{0.99734, 9.802e-6, -2.705e-10, 4.391e-13}; // INERI 2004，正文第 11–12 页，l(T)/l(273 K)
    constexpr std::array<double, 4> high{0.99672, 1.179e-5, -2.429e-9, 1.219e-12};
    const double temperature = point.scalar("temperature");
    const double reference = point.scalar("precomputed.thermal_expansion_reference_temperature");
    const auto& coefficients = temperature < 923.0 ? low : high;
    const auto& reference_coefficients = reference < 923.0 ? low : high;
    const double reference_length = reference_coefficients[0] + reference * (reference_coefficients[1] + reference * (reference_coefficients[2] + reference * reference_coefficients[3]));
    double slope;
    if ((temperature < 923.0) == (reference < 923.0)) // 同分支可对笔记公式做简化
    {
        slope = coefficients[1] + coefficients[2] * (temperature + reference) + coefficients[3] * (temperature * temperature + temperature * reference + reference * reference); // 同段多项式差商约去温差，温度相等时自然取导数极限
    }
    else // 不同分支按照笔记计算
    {
        const double length = coefficients[0] + temperature * (coefficients[1] + temperature * (coefficients[2] + temperature * coefficients[3]));
        slope = (length - reference_length) / (temperature - reference); // 跨段保留原拟合在 923 K 的微小跳差
    }
    const double coefficient = slope / reference_length; // alpha = [f(T)/f(Tref) - 1]/(T - Tref)，K⁻¹
    return {coefficient, coefficient};
}

}
