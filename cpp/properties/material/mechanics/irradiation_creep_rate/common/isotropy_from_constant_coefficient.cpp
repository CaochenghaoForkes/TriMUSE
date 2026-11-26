#include "properties/material/mechanics/irradiation_creep_rate/common/isotropy_from_constant_coefficient.hpp"

namespace trimuse
{

IsotropyFromConstantCoefficient::IsotropyFromConstantCoefficient(const ModelParameterMap& parameters)
    :
    coefficient_(std::get<double>(parameters.at("coefficient")))
{
}

VectorValue IsotropyFromConstantCoefficient::evaluate(const PropertiesStatePoint& point) const
{
    const double factor = coefficient_ * point.scalar("external.fast_neutron_flux");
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
