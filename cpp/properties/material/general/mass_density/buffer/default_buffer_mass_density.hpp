#pragma once

#include "properties/material/general/mass_density/mass_density_model_manager.hpp"

namespace trimuse
{

class DefaultBufferMassDensity final : public MassDensityModel
{
public:
    explicit DefaultBufferMassDensity(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
