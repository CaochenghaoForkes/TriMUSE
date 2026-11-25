#include "properties/material/general/mass_density/kernel/default_uo2_mass_density.hpp"

namespace trimuse
{

DefaultUo2MassDensity::DefaultUo2MassDensity(const ModelParameterMap&)
{
}

double DefaultUo2MassDensity::evaluate(const PropertiesStatePoint&) const
{
    return 10800.0; // kg/m³，固定的制造密度基准值
}

}
