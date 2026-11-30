#pragma once

#include "properties/material/general/initial_heavy_metal_inventory/initial_heavy_metal_inventory_model_manager.hpp"

namespace trimuse
{

class InitialHeavyMetalInventoryFromDensityComposition final : public InitialHeavyMetalInventoryModel
{
public:
    explicit InitialHeavyMetalInventoryFromDensityComposition(const ModelParameterMap& parameters);
    StateValue evaluate(const PropertiesStatePoint& point) const override;
};

}
