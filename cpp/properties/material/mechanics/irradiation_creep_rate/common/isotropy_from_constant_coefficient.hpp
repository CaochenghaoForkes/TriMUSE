#pragma once

#include "properties/material/mechanics/irradiation_creep_rate/irradiation_creep_rate_model_manager.hpp"

namespace trimuse
{

class IsotropyFromConstantCoefficient final : public IrradiationCreepRateModel
{
public:
    explicit IsotropyFromConstantCoefficient(const ModelParameterMap& parameters);
    VectorValue evaluate(const PropertiesStatePoint& point) const override;

private:
    double coefficient_;
};

}
