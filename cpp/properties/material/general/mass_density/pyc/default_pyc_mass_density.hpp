#pragma once

#include "properties/material/general/mass_density/mass_density_model_manager.hpp"

namespace trimuse
{

class DefaultPycMassDensity final : public MassDensityModel
{
public:
    explicit DefaultPycMassDensity(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
