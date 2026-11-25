#pragma once

#include "properties/material/mechanics/solid_fission_swelling/solid_fission_swelling_model_manager.hpp"

namespace trimuse
{

class Ineri2004Uo2SolidFissionSwelling final : public SolidFissionSwellingModel
{
public:
    explicit Ineri2004Uo2SolidFissionSwelling(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;

private:
    double initial_value_;
};

}
