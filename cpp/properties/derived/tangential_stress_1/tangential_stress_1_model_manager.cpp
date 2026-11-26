#include "properties/derived/tangential_stress_1/tangential_stress_1_model_manager.hpp"
#include "properties/derived/tangential_stress_1/from_stress.hpp"

namespace trimuse
{

TangentialStress1Model::~TangentialStress1Model() = default;

void TangentialStress1ModelManager::register_models()
{
    registry_.register_model<TangentialStress1FromStress>("common.from_stress", {"stress", "precomputed.tensor_transform_inverse"});
}

void TangentialStress1ModelManager::assign(int attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[attribute] = registry_.registration(model_name).factory(parameters);
}

double TangentialStress1ModelManager::evaluate(const PropertiesStatePoint& point) const
{
    return region_model_map_.at(point.region_attribute)->evaluate(point);
}

const std::vector<RequiredState>& TangentialStress1ModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
