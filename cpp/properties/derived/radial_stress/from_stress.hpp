#pragma once

#include "properties/derived/radial_stress/radial_stress_model_manager.hpp"

namespace trimuse
{

class RadialStressFromStress final : public RadialStressModel
{
public:
    explicit RadialStressFromStress(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
