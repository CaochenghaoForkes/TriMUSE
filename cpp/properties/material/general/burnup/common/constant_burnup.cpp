#include "properties/material/general/burnup/common/constant_burnup.hpp"

namespace trimuse
{

ConstantBurnup::ConstantBurnup(const ModelParameterMap& parameters)
    :
    ConstantModel(parameters)
{
}

double ConstantBurnup::evaluate(const PropertiesStatePoint& point) const
{
    return std::get<double>(ConstantModel::evaluate(point));
}

}
