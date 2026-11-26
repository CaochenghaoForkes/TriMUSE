#pragma once

#include "properties/derived/tangential_stress_2/tangential_stress_2_model_manager.hpp"

namespace trimuse
{

class TangentialStress2FromStress final : public TangentialStress2Model
{
public:
    explicit TangentialStress2FromStress(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
