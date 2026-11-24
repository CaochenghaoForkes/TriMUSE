#pragma once

#include "properties/material/mechanics/poisson_ratio/poisson_ratio_model_manager.hpp"

namespace trimuse
{

class Bison2021SicPoissonRatio final : public PoissonRatioModel
{
public:
    explicit Bison2021SicPoissonRatio(const ModelParameterMap& parameters);
    VectorValue evaluate(const PropertiesStatePoint& point) const override;
};

}
