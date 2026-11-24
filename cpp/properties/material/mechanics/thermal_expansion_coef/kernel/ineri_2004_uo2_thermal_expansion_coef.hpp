#pragma once

#include "properties/material/mechanics/thermal_expansion_coef/thermal_expansion_coef_model_manager.hpp"

namespace trimuse
{

class Ineri2004Uo2ThermalExpansionCoef final : public ThermalExpansionCoefModel
{
public:
    explicit Ineri2004Uo2ThermalExpansionCoef(const ModelParameterMap& parameters);
    VectorValue evaluate(const PropertiesStatePoint& point) const override;
};

}
