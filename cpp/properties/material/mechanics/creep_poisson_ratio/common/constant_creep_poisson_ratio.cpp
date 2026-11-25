#include "properties/material/mechanics/creep_poisson_ratio/common/constant_creep_poisson_ratio.hpp"

namespace trimuse
{

ConstantCreepPoissonRatio::ConstantCreepPoissonRatio(const ModelParameterMap& parameters)
    :
    ConstantModel(parameters)
{
}

double ConstantCreepPoissonRatio::evaluate(const PropertiesStatePoint& point) const
{
    return std::get<double>(ConstantModel::evaluate(point));
}

}
