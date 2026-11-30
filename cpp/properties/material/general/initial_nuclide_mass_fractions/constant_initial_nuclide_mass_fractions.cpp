#include "properties/material/general/initial_nuclide_mass_fractions/constant_initial_nuclide_mass_fractions.hpp"

namespace trimuse
{

ConstantInitialNuclideMassFractions::ConstantInitialNuclideMassFractions(const ModelParameterMap& parameters)
    :
    ConstantModel(parameters, "vector")
{
}

StateValue ConstantInitialNuclideMassFractions::evaluate(const PropertiesStatePoint& point) const
{
    return ConstantModel::evaluate(point);
}

}
