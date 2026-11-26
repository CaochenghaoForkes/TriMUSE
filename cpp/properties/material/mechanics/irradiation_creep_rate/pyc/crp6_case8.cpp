#include "properties/material/mechanics/irradiation_creep_rate/pyc/crp6_case8.hpp"

namespace trimuse
{

Crp6Case8PycIrradiationCreepRate::Crp6Case8PycIrradiationCreepRate(const ModelParameterMap& parameters)
{
}

VectorValue Crp6Case8PycIrradiationCreepRate::evaluate(const PropertiesStatePoint& point) const
{
    const double temperature = point.scalar("temperature") - 273.15; // 表 9.8 关联式 (d) 使用摄氏温度
    const double coefficient = (4.386e-4 - 9.70e-7 * temperature + 8.0294e-10 * temperature * temperature) * 1e-31; // 由 MPa⁻¹/(10²⁵ n/m²) 转为 m²/Pa
    const double factor = coefficient * point.scalar("external.fast_neutron_flux");
    const double poisson_ratio = point.scalar("material.mechanics.creep_poisson_ratio");
    const auto& stress = point.vector("stress");
    const double trace = stress[0] + stress[1] + stress[2];
    VectorValue rate(6);
    for (int i = 0; i < 6; ++i)
    {
        rate[i] = factor * (1.0 + poisson_ratio) * stress[i];
        if (i < 3)
        {
            rate[i] -= factor * poisson_ratio * trace;
        }
    }
    return rate; // [11,22,33,23,13,12]，张量剪应变率
}

}
