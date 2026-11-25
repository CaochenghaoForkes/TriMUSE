#pragma once

#include "properties/material/general/heavy_metal_molar_mass/heavy_metal_molar_mass_model_manager.hpp"
#include "properties/common/constant.hpp"

namespace trimuse
{

class ConstantHeavyMetalMolarMass final : public HeavyMetalMolarMassModel, private ConstantModel
{
public:
    explicit ConstantHeavyMetalMolarMass(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
