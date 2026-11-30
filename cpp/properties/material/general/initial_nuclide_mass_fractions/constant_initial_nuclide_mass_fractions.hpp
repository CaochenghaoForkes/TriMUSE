#pragma once

#include "properties/material/general/initial_nuclide_mass_fractions/initial_nuclide_mass_fractions_model_manager.hpp"
#include "properties/common/constant.hpp"

namespace trimuse
{

class ConstantInitialNuclideMassFractions final : public InitialNuclideMassFractionsModel, private ConstantModel
{
public:
    explicit ConstantInitialNuclideMassFractions(const ModelParameterMap& parameters);
    StateValue evaluate(const PropertiesStatePoint& point) const override;
};

}
