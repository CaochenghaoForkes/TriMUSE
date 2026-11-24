#include "properties/material/mechanics/thermal_expansion_coef/sic/bison_2021_sic_thermal_expansion_coef.hpp"

namespace trimuse
{

Bison2021SicThermalExpansionCoef::Bison2021SicThermalExpansionCoef(const ModelParameterMap&)
{
}

VectorValue Bison2021SicThermalExpansionCoef::evaluate(const PropertiesStatePoint&) const
{
    return {4.9e-6, 4.9e-6};
}

}
