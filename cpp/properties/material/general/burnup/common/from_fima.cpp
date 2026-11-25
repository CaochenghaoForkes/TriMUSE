#include "properties/material/general/burnup/common/from_fima.hpp"

namespace trimuse
{

BurnupFromFima::BurnupFromFima(const ModelParameterMap&)
{
}

double BurnupFromFima::evaluate(const PropertiesStatePoint& point) const
{
    constexpr double avogadro_constant = 6.02214076e23; // mol⁻¹
    const double fima = point.scalar("derived.burnup_fima_fraction");
    const double energy = point.scalar("external.energy_per_fission"); // J/fission
    const double molar_mass = point.scalar("material.general.heavy_metal_molar_mass"); // kg/mol，初始重金属平均摩尔质量
    return fima * avogadro_constant * energy / molar_mass; // J/kgHM，累计燃耗，直接换算而不重复积分
}

}
