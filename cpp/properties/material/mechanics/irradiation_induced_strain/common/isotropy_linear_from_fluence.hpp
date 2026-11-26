#pragma once

#include "properties/material/mechanics/irradiation_induced_strain/irradiation_induced_strain_model_manager.hpp"

namespace trimuse
{

class IsotropyLinearFromFluence final : public IrradiationInducedStrainModel
{
public:
    explicit IsotropyLinearFromFluence(const ModelParameterMap& parameters);
    VectorValue evaluate(const PropertiesStatePoint& point) const override;

private:
    double initial_value_;
    double strain_per_fluence_;
};

}
