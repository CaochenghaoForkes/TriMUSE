#pragma once

#include "properties/material/general/mass_density/mass_density_model_manager.hpp"

namespace trimuse
{

class DefaultUo2MassDensity final : public MassDensityModel
{
public:
    explicit DefaultUo2MassDensity(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
