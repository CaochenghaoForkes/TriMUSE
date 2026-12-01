#pragma once

#include "properties/material/mechanics/irradiation_induced_strain/irradiation_induced_strain_model_manager.hpp"

namespace trimuse
{

class Crp6Case12PycIrradiationInducedStrain final : public IrradiationInducedStrainModel
{
public:
    explicit Crp6Case12PycIrradiationInducedStrain(const ModelParameterMap& parameters);
    VectorValue evaluate(const PropertiesStatePoint& point) const override;

private:
    double initial_value_;
};

}
