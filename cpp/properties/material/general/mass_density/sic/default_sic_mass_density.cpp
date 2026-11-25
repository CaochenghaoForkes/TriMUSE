#include "properties/material/general/mass_density/sic/default_sic_mass_density.hpp"

namespace trimuse
{

DefaultSicMassDensity::DefaultSicMassDensity(const ModelParameterMap&)
{
}

double DefaultSicMassDensity::evaluate(const PropertiesStatePoint&) const
{
    return 3200.0; // kg/m³，固定的制造密度基准值
}

}
