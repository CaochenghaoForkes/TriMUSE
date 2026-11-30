#include "properties/material/general/initial_heavy_metal_inventory/initial_heavy_metal_inventory_model_manager.hpp"
#include "properties/material/general/initial_heavy_metal_inventory/constant_initial_heavy_metal_inventory.hpp"
#include "properties/material/general/initial_heavy_metal_inventory/from_density_composition.hpp"

namespace trimuse
{

InitialHeavyMetalInventoryModel::~InitialHeavyMetalInventoryModel() = default;

void InitialHeavyMetalInventoryModelManager::register_models()
{
    registry_.register_model<ConstantInitialHeavyMetalInventory>("common.constant");
    registry_.register_model<InitialHeavyMetalInventoryFromDensityComposition>("common.from_density_composition", {"material.general.initial_heavy_metal_inventory", {"material.general.mass_density", true}, {"precomputed.initial_domain_quadrature_weight", true}, "material.general.initial_nuclide_symbols", "material.general.initial_nuclide_mass_fractions"});
}

void InitialHeavyMetalInventoryModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

StateValue InitialHeavyMetalInventoryModelManager::evaluate(const PropertiesStatePoint& point) const
{
    return region_model_map_.at(point.region_attribute)->evaluate(point);
}

const std::vector<RequiredState>& InitialHeavyMetalInventoryModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
