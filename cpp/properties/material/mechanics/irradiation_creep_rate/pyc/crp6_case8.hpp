#pragma once

#include "properties/material/mechanics/irradiation_creep_rate/irradiation_creep_rate_model_manager.hpp"

namespace trimuse
{

class Crp6Case8PycIrradiationCreepRate final : public IrradiationCreepRateModel
{
public:
    explicit Crp6Case8PycIrradiationCreepRate(const ModelParameterMap& parameters);
    VectorValue evaluate(const PropertiesStatePoint& point) const override;
};

}
