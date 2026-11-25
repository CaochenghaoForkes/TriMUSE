#pragma once

#include "properties/material/mechanics/irradiation_induced_strain/irradiation_induced_strain_model_manager.hpp"

namespace trimuse
{

class Bison2021BufferIrradiationInducedStrain final : public IrradiationInducedStrainModel
{
public:
    explicit Bison2021BufferIrradiationInducedStrain(const ModelParameterMap& parameters);
    VectorValue evaluate(const PropertiesStatePoint& point) const override;

private:
    double initial_value_;
};

}
