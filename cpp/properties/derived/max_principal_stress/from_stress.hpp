#pragma once

#include "properties/derived/max_principal_stress/max_principal_stress_model_manager.hpp"

namespace trimuse
{

class MaxPrincipalStressFromStress final : public MaxPrincipalStressModel
{
public:
    explicit MaxPrincipalStressFromStress(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
