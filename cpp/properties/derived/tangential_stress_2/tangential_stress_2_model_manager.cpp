#include "properties/derived/tangential_stress_2/tangential_stress_2_model_manager.hpp"
#include "properties/derived/tangential_stress_2/from_stress.hpp"

namespace trimuse
{

TangentialStress2Model::~TangentialStress2Model() = default;

void TangentialStress2ModelManager::register_models()
{
    registry_.register_model<TangentialStress2FromStress>("common.from_stress", {"stress", "precomputed.tensor_transform_inverse"});
}

void TangentialStress2ModelManager::assign(int attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[attribute] = registry_.registration(model_name).factory(parameters);
}

double TangentialStress2ModelManager::evaluate(const PropertiesStatePoint& point) const
{
    return region_model_map_.at(point.region_attribute)->evaluate(point);
}

const std::vector<RequiredState>& TangentialStress2ModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
