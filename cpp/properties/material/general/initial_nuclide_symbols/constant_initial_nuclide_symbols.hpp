#pragma once

#include "properties/material/general/initial_nuclide_symbols/initial_nuclide_symbols_model_manager.hpp"
#include "properties/common/constant.hpp"

namespace trimuse
{

class ConstantInitialNuclideSymbols final : public InitialNuclideSymbolsModel, private ConstantModel
{
public:
    explicit ConstantInitialNuclideSymbols(const ModelParameterMap& parameters);
    StateValue evaluate(const PropertiesStatePoint& point) const override;
};

}
