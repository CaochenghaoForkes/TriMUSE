#pragma once

#include "properties/material/general/porosity/porosity_model_manager.hpp"

namespace trimuse
{

class DefaultBufferPorosity final : public PorosityModel
{
public:
    explicit DefaultBufferPorosity(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
