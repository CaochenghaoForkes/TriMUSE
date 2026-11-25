#pragma once

#include "properties/material/mechanics/creep_poisson_ratio/creep_poisson_ratio_model_manager.hpp"

namespace trimuse
{

class Bison2021CreepPoissonRatio final : public CreepPoissonRatioModel
{
public:
    explicit Bison2021CreepPoissonRatio(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
