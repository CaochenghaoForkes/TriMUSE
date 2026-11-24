#pragma once

#include "properties/material/mechanics/thermal_expansion_coef/thermal_expansion_coef_model_manager.hpp"

namespace trimuse
{

class Bison2021SicThermalExpansionCoef final : public ThermalExpansionCoefModel
{
public:
    explicit Bison2021SicThermalExpansionCoef(const ModelParameterMap& parameters);
    VectorValue evaluate(const PropertiesStatePoint& point) const override;
};

}
