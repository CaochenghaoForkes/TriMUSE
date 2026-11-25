#include "properties/material/mechanics/gaseous_fission_swelling/gaseous_fission_swelling_model_manager.hpp"
#include "properties/material/mechanics/gaseous_fission_swelling/kernel/ineri_2004_uo2.hpp"

namespace trimuse
{

GaseousFissionSwellingModel::~GaseousFissionSwellingModel() = default;

void GaseousFissionSwellingModelManager::register_models()
{
    registry_.register_model<Ineri2004Uo2GaseousFissionSwelling>("kernel.ineri_2004_uo2", {"material.mechanics.gaseous_fission_swelling", "material.general.burnup", RequiredState{"material.general.burnup", false, true}, "temperature"});
}

void GaseousFissionSwellingModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

double GaseousFissionSwellingModelManager::evaluate(const PropertiesStatePoint& state_point) const
{
    return region_model_map_.at(state_point.region_attribute)->evaluate(state_point);
}

const std::vector<RequiredState>& GaseousFissionSwellingModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
