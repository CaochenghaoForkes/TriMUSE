#include "properties/material/mechanics/fission_swelling/fission_swelling_model_manager.hpp"
#include "properties/material/mechanics/fission_swelling/common/from_solid_gaseous_fp.hpp"

namespace trimuse
{

FissionSwellingModel::~FissionSwellingModel() = default;

void FissionSwellingModelManager::register_models()
{
    registry_.register_model<FissionSwellingFromSolidGaseousFp>("common.from_solid_gaseous_fp", {"material.mechanics.solid_fission_swelling", "material.mechanics.gaseous_fission_swelling"});
}

void FissionSwellingModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

double FissionSwellingModelManager::evaluate(const PropertiesStatePoint& state_point) const
{
    return region_model_map_.at(state_point.region_attribute)->evaluate(state_point);
}

const std::vector<RequiredState>& FissionSwellingModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
