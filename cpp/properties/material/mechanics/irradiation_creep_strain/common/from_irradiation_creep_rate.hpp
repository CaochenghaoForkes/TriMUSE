#pragma once

#include "properties/material/mechanics/irradiation_creep_strain/irradiation_creep_strain_model_manager.hpp"

namespace trimuse
{

class FromIrradiationCreepRate final : public IrradiationCreepStrainModel
{
public:
    explicit FromIrradiationCreepRate(const ModelParameterMap& parameters);
    VectorValue evaluate(const PropertiesStatePoint& point) const override;

private:
    VectorValue initial_value_;
};

}
