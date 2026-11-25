#pragma once

#include "properties/material/general/porosity/porosity_model_manager.hpp"

namespace trimuse
{

class DefaultPycPorosity final : public PorosityModel
{
public:
    explicit DefaultPycPorosity(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
