#include "properties/derived/von_mises_stress/von_mises_stress_model_manager.hpp"
#include "properties/derived/von_mises_stress/from_stress.hpp"

namespace trimuse
{

VonMisesStressModel::~VonMisesStressModel() = default;

void VonMisesStressModelManager::register_models()
{
    registry_.register_model<VonMisesStressFromStress>("common.from_stress", {"stress"});
}

void VonMisesStressModelManager::assign(int attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[attribute] = registry_.registration(model_name).factory(parameters);
}

double VonMisesStressModelManager::evaluate(const PropertiesStatePoint& point) const
{
    return region_model_map_.at(point.region_attribute)->evaluate(point);
}

const std::vector<RequiredState>& VonMisesStressModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
