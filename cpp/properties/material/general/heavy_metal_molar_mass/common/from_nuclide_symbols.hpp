#pragma once

#include "properties/material/general/heavy_metal_molar_mass/heavy_metal_molar_mass_model_manager.hpp"

namespace trimuse
{

class HeavyMetalMolarMassFromNuclideSymbols final : public HeavyMetalMolarMassModel
{
public:
    explicit HeavyMetalMolarMassFromNuclideSymbols(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
