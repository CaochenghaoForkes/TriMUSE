#pragma once

#include "properties/derived/tangential_stress_1/tangential_stress_1_model_manager.hpp"

namespace trimuse
{

class TangentialStress1FromStress final : public TangentialStress1Model
{
public:
    explicit TangentialStress1FromStress(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
