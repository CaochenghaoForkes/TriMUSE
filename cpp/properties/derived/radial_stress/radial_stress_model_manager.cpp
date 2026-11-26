#include "properties/derived/radial_stress/radial_stress_model_manager.hpp"
#include "properties/derived/radial_stress/from_stress.hpp"

namespace trimuse
{

RadialStressModel::~RadialStressModel() = default;

void RadialStressModelManager::register_models()
{
    registry_.register_model<RadialStressFromStress>("common.from_stress", {"stress", "precomputed.tensor_transform_inverse"});
}

void RadialStressModelManager::assign(int attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[attribute] = registry_.registration(model_name).factory(parameters);
}

double RadialStressModelManager::evaluate(const PropertiesStatePoint& point) const
{
    return region_model_map_.at(point.region_attribute)->evaluate(point);
}

const std::vector<RequiredState>& RadialStressModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
