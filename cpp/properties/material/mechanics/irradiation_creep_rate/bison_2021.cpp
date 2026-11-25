#include "properties/material/mechanics/irradiation_creep_rate/bison_2021.hpp"

#include <algorithm>

namespace trimuse
{

Bison2021IrradiationCreepRate::Bison2021IrradiationCreepRate(const ModelParameterMap&)
{
}

VectorValue Bison2021IrradiationCreepRate::evaluate(const PropertiesStatePoint& point) const
{
    const double temperature = std::clamp(point.scalar("temperature") - 273.15, 600.0, 1350.0); // 关联式使用限幅后的摄氏温度
    const double density = point.scalar("material.general.mass_density") / 1000.0; // kg/m³ -> g/cm³
    const double coefficient = (2.193e-29 - 4.85e-32 * temperature + 4.0147e-35 * temperature * temperature) * (1.0 + 2.38 * (1.9 - density)) * 2.0; // MPa 应力和物理快中子通量对应的蠕变系数，倍率固定为 2
    const double factor = coefficient * 1e-6 * point.scalar("external.fast_neutron_flux"); // 系数由 MPa⁻¹ 换为 Pa⁻¹，通量不除以 10²⁵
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
    return rate; // [11,22,33,23,13,12]，张量剪应变率，不乘以 2
}

}
