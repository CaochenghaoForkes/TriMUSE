#include "properties/material/mechanics/irradiation_creep_strain/irradiation_creep_strain_model_manager.hpp"
#include "properties/material/mechanics/irradiation_creep_strain/common/from_irradiation_creep_rate.hpp"

namespace trimuse
{

IrradiationCreepStrainModel::~IrradiationCreepStrainModel() = default;

void IrradiationCreepStrainModelManager::register_models()
{
    registry_.register_model<FromIrradiationCreepRate>("common.from_irradiation_creep_rate", {"material.mechanics.irradiation_creep_strain", "material.mechanics.irradiation_creep_rate", "external.time_step"});
}

void IrradiationCreepStrainModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

VectorValue IrradiationCreepStrainModelManager::evaluate(const PropertiesStatePoint& state_point) const
{
    return region_model_map_.at(state_point.region_attribute)->evaluate(state_point);
}

const std::vector<RequiredState>& IrradiationCreepStrainModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
