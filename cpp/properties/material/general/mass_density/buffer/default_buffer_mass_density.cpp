#include "properties/material/general/mass_density/buffer/default_buffer_mass_density.hpp"

namespace trimuse
{

DefaultBufferMassDensity::DefaultBufferMassDensity(const ModelParameterMap&)
{
}

double DefaultBufferMassDensity::evaluate(const PropertiesStatePoint&) const
{
    return 1000.0; // kg/m³，固定的制造密度基准值
}

}
