#pragma once

#include "properties/derived/von_mises_stress/von_mises_stress_model_manager.hpp"

namespace trimuse
{

class VonMisesStressFromStress final : public VonMisesStressModel
{
public:
    explicit VonMisesStressFromStress(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
