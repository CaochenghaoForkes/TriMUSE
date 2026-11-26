#include "properties/derived/max_principal_stress/max_principal_stress_model_manager.hpp"
#include "properties/derived/max_principal_stress/from_stress.hpp"

namespace trimuse
{

MaxPrincipalStressModel::~MaxPrincipalStressModel() = default;

void MaxPrincipalStressModelManager::register_models()
{
    registry_.register_model<MaxPrincipalStressFromStress>("common.from_stress", {"stress"});
}

void MaxPrincipalStressModelManager::assign(int attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[attribute] = registry_.registration(model_name).factory(parameters);
}

double MaxPrincipalStressModelManager::evaluate(const PropertiesStatePoint& point) const
{
    return region_model_map_.at(point.region_attribute)->evaluate(point);
}

const std::vector<RequiredState>& MaxPrincipalStressModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
