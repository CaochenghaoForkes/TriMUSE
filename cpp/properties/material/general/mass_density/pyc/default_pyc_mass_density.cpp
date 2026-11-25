#include "properties/material/general/mass_density/pyc/default_pyc_mass_density.hpp"

namespace trimuse
{

DefaultPycMassDensity::DefaultPycMassDensity(const ModelParameterMap&)
{
}

double DefaultPycMassDensity::evaluate(const PropertiesStatePoint&) const
{
    return 1900.0; // kg/m³，固定的制造密度基准值
}

}
