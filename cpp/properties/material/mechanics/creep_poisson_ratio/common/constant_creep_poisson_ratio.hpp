#pragma once

#include "properties/material/mechanics/creep_poisson_ratio/creep_poisson_ratio_model_manager.hpp"
#include "properties/common/constant.hpp"

namespace trimuse
{

class ConstantCreepPoissonRatio final : public CreepPoissonRatioModel, private ConstantModel
{
public:
    explicit ConstantCreepPoissonRatio(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
