#include "properties/material/mechanics/irradiation_induced_strain/common/isotropy_linear_from_fluence.hpp"

namespace trimuse
{

IsotropyLinearFromFluence::IsotropyLinearFromFluence(const ModelParameterMap& parameters)
    :
    initial_value_(std::get<double>(parameters.at("initial_value"))),
    strain_per_fluence_(std::get<double>(parameters.at("strain_per_fluence")))
{
}

VectorValue IsotropyLinearFromFluence::evaluate(const PropertiesStatePoint& point) const
{
    const double strain = initial_value_ + strain_per_fluence_ * point.scalar("assembly.fast_neutron_fluence");
    return {strain, strain}; // 径向与切向累计线应变
}

}
