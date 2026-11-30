#include "properties/material/general/initial_nuclide_symbols/constant_initial_nuclide_symbols.hpp"

namespace trimuse
{

ConstantInitialNuclideSymbols::ConstantInitialNuclideSymbols(const ModelParameterMap& parameters)
    :
    ConstantModel(parameters, "string_array")
{
}

StateValue ConstantInitialNuclideSymbols::evaluate(const PropertiesStatePoint& point) const
{
    return ConstantModel::evaluate(point);
}

}
