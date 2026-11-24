#pragma once

#include "properties/material/thermal/conductivity/conductivity_model_manager.hpp"

namespace trimuse
{

class Bison2021PycConductivity final : public ConductivityModel
{
public:
    explicit Bison2021PycConductivity(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
