#pragma once

#include "properties/material/mechanics/gaseous_fission_swelling/gaseous_fission_swelling_model_manager.hpp"

namespace trimuse
{

class Ineri2004Uo2GaseousFissionSwelling final : public GaseousFissionSwellingModel
{
public:
    explicit Ineri2004Uo2GaseousFissionSwelling(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;

private:
    double initial_value_;
};

}
