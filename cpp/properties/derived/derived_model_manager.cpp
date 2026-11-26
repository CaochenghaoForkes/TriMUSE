#include "properties/derived/derived_model_manager.hpp"

#include <stdexcept>

namespace trimuse
{

DerivedModelManager::DerivedModelManager()
{
    register_models();
}

void DerivedModelManager::register_models()
{
    tangential_stress_2_model_manager_.register_models();
    tangential_stress_1_model_manager_.register_models();
    radial_stress_model_manager_.register_models();
    von_mises_stress_model_manager_.register_models();
    max_principal_stress_model_manager_.register_models();
    irradiation_time_model_manager_.register_models();
    burnup_fima_fraction_model_manager_.register_models();
    region_volume_model_manager_.register_models();
    volumetric_power_model_manager_.register_models();
    average_volumetric_fission_rate_model_manager_.register_models();
    fission_gas_production_rate_model_manager_.register_models();
    heat_transfer_coef_model_manager_.register_models();
    mass_transfer_coef_model_manager_.register_models();
    volumetric_nuclide_birth_rate_model_manager_.register_models();
    fast_neutron_fluence_model_manager_.register_models();
}

void DerivedModelManager::assign(const std::string& name, int attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    if (name == "tangential_stress_2")
    {
        tangential_stress_2_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "tangential_stress_1")
    {
        tangential_stress_1_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "radial_stress")
    {
        radial_stress_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "von_mises_stress")
    {
        von_mises_stress_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "max_principal_stress")
    {
        max_principal_stress_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "derived.irradiation_time")
    {
        irradiation_time_model_manager_.assign(model_name, parameters);
        return;
    }
    if (name == "derived.burnup_fima_fraction")
    {
        burnup_fima_fraction_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "derived.region_volume")
    {
        region_volume_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "derived.volumetric_power")
    {
        volumetric_power_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "derived.average_volumetric_fission_rate")
    {
        average_volumetric_fission_rate_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "derived.fission_gas_production_rate")
    {
        fission_gas_production_rate_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "derived.heat_transfer_coef")
    {
        heat_transfer_coef_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "derived.volumetric_nuclide_birth_rate")
    {
        volumetric_nuclide_birth_rate_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "derived.mass_transfer_coef")
    {
        mass_transfer_coef_model_manager_.assign(attribute, model_name, parameters);
        return;
    }
    if (name == "derived.fast_neutron_fluence")
    {
        fast_neutron_fluence_model_manager_.assign(model_name, parameters);
        return;
    }
    throw std::out_of_range("尚未支持的派生量: " + name);
}

StateValue DerivedModelManager::evaluate(const std::string& name, const PropertiesStatePoint& point) const
{
    if (name == "tangential_stress_2")
    {
        return tangential_stress_2_model_manager_.evaluate(point);
    }
    if (name == "tangential_stress_1")
    {
        return tangential_stress_1_model_manager_.evaluate(point);
    }
    if (name == "radial_stress")
    {
        return radial_stress_model_manager_.evaluate(point);
    }
    if (name == "von_mises_stress")
    {
        return von_mises_stress_model_manager_.evaluate(point);
    }
    if (name == "max_principal_stress")
    {
        return max_principal_stress_model_manager_.evaluate(point);
    }
    if (name == "derived.irradiation_time")
    {
        return irradiation_time_model_manager_.evaluate(point);
    }
    if (name == "derived.burnup_fima_fraction")
    {
        return burnup_fima_fraction_model_manager_.evaluate(point);
    }
    if (name == "derived.region_volume")
    {
        return region_volume_model_manager_.evaluate(point);
    }
    if (name == "derived.volumetric_power")
    {
        return volumetric_power_model_manager_.evaluate(point);
    }
    if (name == "derived.average_volumetric_fission_rate")
    {
        return average_volumetric_fission_rate_model_manager_.evaluate(point);
    }
    if (name == "derived.fission_gas_production_rate")
    {
        return fission_gas_production_rate_model_manager_.evaluate(point);
    }
    if (name == "derived.heat_transfer_coef")
    {
        return heat_transfer_coef_model_manager_.evaluate(point);
    }
    if (name == "derived.volumetric_nuclide_birth_rate")
    {
        return volumetric_nuclide_birth_rate_model_manager_.evaluate(point);
    }
    if (name == "derived.mass_transfer_coef")
    {
        return mass_transfer_coef_model_manager_.evaluate(point);
    }
    if (name == "derived.fast_neutron_fluence")
    {
        return fast_neutron_fluence_model_manager_.evaluate(point);
    }
    throw std::out_of_range("尚未支持的派生量: " + name);
}

const std::vector<RequiredState>& DerivedModelManager::required_states(const std::string& name, const std::string& model_name) const
{
    if (name == "tangential_stress_2")
    {
        return tangential_stress_2_model_manager_.required_states(model_name);
    }
    if (name == "tangential_stress_1")
    {
        return tangential_stress_1_model_manager_.required_states(model_name);
    }
    if (name == "radial_stress")
    {
        return radial_stress_model_manager_.required_states(model_name);
    }
    if (name == "von_mises_stress")
    {
        return von_mises_stress_model_manager_.required_states(model_name);
    }
    if (name == "max_principal_stress")
    {
        return max_principal_stress_model_manager_.required_states(model_name);
    }
    if (name == "derived.irradiation_time")
    {
        return irradiation_time_model_manager_.required_states(model_name);
    }
    if (name == "derived.burnup_fima_fraction")
    {
        return burnup_fima_fraction_model_manager_.required_states(model_name);
    }
    if (name == "derived.region_volume")
    {
        return region_volume_model_manager_.required_states(model_name);
    }
    if (name == "derived.volumetric_power")
    {
        return volumetric_power_model_manager_.required_states(model_name);
    }
    if (name == "derived.average_volumetric_fission_rate")
    {
        return average_volumetric_fission_rate_model_manager_.required_states(model_name);
    }
    if (name == "derived.fission_gas_production_rate")
    {
        return fission_gas_production_rate_model_manager_.required_states(model_name);
    }
    if (name == "derived.heat_transfer_coef")
    {
        return heat_transfer_coef_model_manager_.required_states(model_name);
    }
    if (name == "derived.volumetric_nuclide_birth_rate")
    {
        return volumetric_nuclide_birth_rate_model_manager_.required_states(model_name);
    }
    if (name == "derived.mass_transfer_coef")
    {
        return mass_transfer_coef_model_manager_.required_states(model_name);
    }
    if (name == "derived.fast_neutron_fluence")
    {
        return fast_neutron_fluence_model_manager_.required_states(model_name);
    }
    throw std::out_of_range("尚未支持的派生量: " + name);
}

}
