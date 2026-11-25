#pragma once

#include "properties/material/mechanics/fission_swelling/fission_swelling_model_manager.hpp"

namespace trimuse
{

class FissionSwellingFromSolidGaseousFp final : public FissionSwellingModel
{
public:
    explicit FissionSwellingFromSolidGaseousFp(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
