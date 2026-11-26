#include "properties/material/mechanics/irradiation_creep_rate/common/isotropy_from_constant_coefficient.hpp"
#include "properties/material/mechanics/irradiation_creep_rate/irradiation_creep_rate_model_manager.hpp"
#include "properties/material/mechanics/irradiation_creep_rate/bison_2021.hpp"
#include "properties/material/mechanics/irradiation_creep_rate/pyc/crp6_case8.hpp"

namespace trimuse
{

IrradiationCreepRateModel::~IrradiationCreepRateModel() = default;

void IrradiationCreepRateModelManager::register_models()
{
    registry_.register_model<Crp6Case8PycIrradiationCreepRate>("pyc.crp6_case8", {"temperature", "stress", "material.mechanics.creep_poisson_ratio", "external.fast_neutron_flux"});
    registry_.register_model<IsotropyFromConstantCoefficient>("common.isotropy_from_constant_coefficient", {"stress", "material.mechanics.creep_poisson_ratio", "external.fast_neutron_flux"});
    registry_.register_model<Bison2021IrradiationCreepRate>("buffer.bison_2021", {"temperature", "stress", "material.general.mass_density", "material.mechanics.creep_poisson_ratio", "external.fast_neutron_flux"});
    registry_.register_model<Bison2021IrradiationCreepRate>("pyc.bison_2021", {"temperature", "stress", "material.general.mass_density", "material.mechanics.creep_poisson_ratio", "external.fast_neutron_flux"});
}

void IrradiationCreepRateModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

VectorValue IrradiationCreepRateModelManager::evaluate(const PropertiesStatePoint& state_point) const
{
    return region_model_map_.at(state_point.region_attribute)->evaluate(state_point);
}

const std::vector<RequiredState>& IrradiationCreepRateModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
