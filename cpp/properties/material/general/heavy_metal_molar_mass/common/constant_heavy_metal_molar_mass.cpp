#include "properties/material/general/heavy_metal_molar_mass/common/constant_heavy_metal_molar_mass.hpp"

namespace trimuse
{

ConstantHeavyMetalMolarMass::ConstantHeavyMetalMolarMass(const ModelParameterMap& parameters)
    :
    ConstantModel(parameters)
{
}

double ConstantHeavyMetalMolarMass::evaluate(const PropertiesStatePoint& point) const
{
    return std::get<double>(ConstantModel::evaluate(point));
}

}
