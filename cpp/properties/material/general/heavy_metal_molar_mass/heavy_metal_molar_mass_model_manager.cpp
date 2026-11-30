#include "properties/material/general/heavy_metal_molar_mass/heavy_metal_molar_mass_model_manager.hpp"
#include "properties/material/general/heavy_metal_molar_mass/common/constant_heavy_metal_molar_mass.hpp"
#include "properties/material/general/heavy_metal_molar_mass/common/from_nuclide_symbols.hpp"

namespace trimuse
{

HeavyMetalMolarMassModel::~HeavyMetalMolarMassModel() = default;

void HeavyMetalMolarMassModelManager::register_models()
{
    registry_.register_model<ConstantHeavyMetalMolarMass>("common.constant");
    registry_.register_model<HeavyMetalMolarMassFromNuclideSymbols>("common.from_nuclide_symbols", {"material.general.initial_nuclide_symbols", "material.general.initial_nuclide_mass_fractions"});
}

void HeavyMetalMolarMassModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

double HeavyMetalMolarMassModelManager::evaluate(const PropertiesStatePoint& state_point) const
{
    return region_model_map_.at(state_point.region_attribute)->evaluate(state_point);
}

const std::vector<RequiredState>& HeavyMetalMolarMassModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
