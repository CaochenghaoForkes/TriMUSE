#include "properties/material/mechanics/solid_fission_swelling/solid_fission_swelling_model_manager.hpp"
#include "properties/material/mechanics/solid_fission_swelling/kernel/ineri_2004_uo2.hpp"

namespace trimuse
{

SolidFissionSwellingModel::~SolidFissionSwellingModel() = default;

void SolidFissionSwellingModelManager::register_models()
{
    registry_.register_model<Ineri2004Uo2SolidFissionSwelling>("kernel.ineri_2004_uo2", {"material.mechanics.solid_fission_swelling", "material.general.burnup", RequiredState{"material.general.burnup", false, true}});
}

void SolidFissionSwellingModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

double SolidFissionSwellingModelManager::evaluate(const PropertiesStatePoint& state_point) const
{
    return region_model_map_.at(state_point.region_attribute)->evaluate(state_point);
}

const std::vector<RequiredState>& SolidFissionSwellingModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
