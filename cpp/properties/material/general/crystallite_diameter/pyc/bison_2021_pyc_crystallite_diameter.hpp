#pragma once

#include "properties/material/general/crystallite_diameter/crystallite_diameter_model_manager.hpp"

namespace trimuse
{

class Bison2021PycCrystalliteDiameter final : public CrystalliteDiameterModel
{
public:
    explicit Bison2021PycCrystalliteDiameter(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
