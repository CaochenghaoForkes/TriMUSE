#pragma once

#include "properties/material/thermal/specific_heat/specific_heat_model_manager.hpp"

namespace trimuse
{

class Bison2021BufferSpecificHeat final : public SpecificHeatModel
{
public:
    explicit Bison2021BufferSpecificHeat(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
