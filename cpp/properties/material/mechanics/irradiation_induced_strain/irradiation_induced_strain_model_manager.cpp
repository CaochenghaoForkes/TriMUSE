#include "properties/material/mechanics/irradiation_induced_strain/common/isotropy_linear_from_fluence.hpp"
#include "properties/material/mechanics/irradiation_induced_strain/irradiation_induced_strain_model_manager.hpp"
#include "properties/material/mechanics/irradiation_induced_strain/buffer/bison_2021.hpp"
#include "properties/material/mechanics/irradiation_induced_strain/pyc/bison_2021.hpp"
#include "properties/material/mechanics/irradiation_induced_strain/pyc/crp6_case4d.hpp"
#include "properties/material/mechanics/irradiation_induced_strain/pyc/crp6_case7.hpp"
#include "properties/material/mechanics/irradiation_induced_strain/pyc/crp6_case8.hpp"
#include "properties/material/mechanics/irradiation_induced_strain/pyc/crp6_case9.hpp"
#include "properties/material/mechanics/irradiation_induced_strain/pyc/crp6_case12.hpp"

namespace trimuse
{

IrradiationInducedStrainModel::~IrradiationInducedStrainModel() = default;

void IrradiationInducedStrainModelManager::register_models()
{
    registry_.register_model<Crp6Case4dPycIrradiationInducedStrain>("pyc.crp6_case4d", {"material.mechanics.irradiation_induced_strain", "assembly.fast_neutron_fluence", RequiredState{"assembly.fast_neutron_fluence", false, true}});
    registry_.register_model<Crp6Case7PycIrradiationInducedStrain>("pyc.crp6_case7", {"material.mechanics.irradiation_induced_strain", "assembly.fast_neutron_fluence", RequiredState{"assembly.fast_neutron_fluence", false, true}});
    registry_.register_model<Crp6Case8PycIrradiationInducedStrain>("pyc.crp6_case8", {"material.mechanics.irradiation_induced_strain", "assembly.fast_neutron_fluence", RequiredState{"assembly.fast_neutron_fluence", false, true}});
    registry_.register_model<Crp6Case9PycIrradiationInducedStrain>("pyc.crp6_case9", {"material.mechanics.irradiation_induced_strain", "assembly.fast_neutron_fluence", RequiredState{"assembly.fast_neutron_fluence", false, true}});
    registry_.register_model<Crp6Case12PycIrradiationInducedStrain>("pyc.crp6_case12", {"material.mechanics.irradiation_induced_strain", "assembly.fast_neutron_fluence", RequiredState{"assembly.fast_neutron_fluence", false, true}});
    registry_.register_model<IsotropyLinearFromFluence>("common.isotropy_linear_from_fluence", {"assembly.fast_neutron_fluence"});
    registry_.register_model<Bison2021BufferIrradiationInducedStrain>("buffer.bison_2021", {"material.mechanics.irradiation_induced_strain", "temperature", RequiredState{"temperature", false, true}, "material.general.mass_density", RequiredState{"material.general.mass_density", false, true}, "assembly.fast_neutron_fluence", RequiredState{"assembly.fast_neutron_fluence", false, true}});
    registry_.register_model<Bison2021PycIrradiationInducedStrain>("pyc.bison_2021", {"material.mechanics.irradiation_induced_strain", "temperature", RequiredState{"temperature", false, true}, "material.general.mass_density", RequiredState{"material.general.mass_density", false, true}, "material.general.bacon_anisotropy_factor", RequiredState{"material.general.bacon_anisotropy_factor", false, true}, "assembly.fast_neutron_fluence", RequiredState{"assembly.fast_neutron_fluence", false, true}});
}

void IrradiationInducedStrainModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

VectorValue IrradiationInducedStrainModelManager::evaluate(const PropertiesStatePoint& state_point) const
{
    return region_model_map_.at(state_point.region_attribute)->evaluate(state_point);
}

const std::vector<RequiredState>& IrradiationInducedStrainModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
