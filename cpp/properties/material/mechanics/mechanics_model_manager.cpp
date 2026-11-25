#include "properties/material/mechanics/mechanics_model_manager.hpp"

#include <stdexcept>

namespace trimuse
{

void MechanicsModelManager::register_models()
{
    young_modulus_model_manager_.register_models();
    poisson_ratio_model_manager_.register_models();
    shear_modulus_model_manager_.register_models();
    elasticity_tensor_model_manager_.register_models();
    thermal_expansion_coef_model_manager_.register_models();
    gaseous_fission_swelling_model_manager_.register_models();
    solid_fission_swelling_model_manager_.register_models();
    fission_swelling_model_manager_.register_models();
    creep_poisson_ratio_model_manager_.register_models();
    irradiation_creep_rate_model_manager_.register_models();
    irradiation_creep_strain_model_manager_.register_models();
    irradiation_induced_strain_model_manager_.register_models();
}

void MechanicsModelManager::assign(int region_attribute, const std::string& property_name, const std::string& model_name, const ModelParameterMap& parameters)
{
    if (property_name == "material.mechanics.young_modulus")
    {
        young_modulus_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.poisson_ratio")
    {
        poisson_ratio_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.shear_modulus")
    {
        shear_modulus_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.elasticity_tensor")
    {
        elasticity_tensor_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.thermal_expansion_coef")
    {
        thermal_expansion_coef_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.gaseous_fission_swelling")
    {
        gaseous_fission_swelling_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.solid_fission_swelling")
    {
        solid_fission_swelling_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.fission_swelling")
    {
        fission_swelling_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.creep_poisson_ratio")
    {
        creep_poisson_ratio_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.irradiation_creep_rate")
    {
        irradiation_creep_rate_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.irradiation_creep_strain")
    {
        irradiation_creep_strain_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.mechanics.irradiation_induced_strain")
    {
        irradiation_induced_strain_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    throw std::out_of_range("尚未支持的力学物性: " + property_name);
}

StateValue MechanicsModelManager::evaluate(const std::string& property_name, const PropertiesStatePoint& state_point) const
{
    if (property_name == "material.mechanics.young_modulus")
    {
        return young_modulus_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.poisson_ratio")
    {
        return poisson_ratio_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.shear_modulus")
    {
        return shear_modulus_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.elasticity_tensor")
    {
        return elasticity_tensor_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.thermal_expansion_coef")
    {
        return thermal_expansion_coef_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.gaseous_fission_swelling")
    {
        return gaseous_fission_swelling_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.solid_fission_swelling")
    {
        return solid_fission_swelling_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.fission_swelling")
    {
        return fission_swelling_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.creep_poisson_ratio")
    {
        return creep_poisson_ratio_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.irradiation_creep_rate")
    {
        return irradiation_creep_rate_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.irradiation_creep_strain")
    {
        return irradiation_creep_strain_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.mechanics.irradiation_induced_strain")
    {
        return irradiation_induced_strain_model_manager_.evaluate(state_point);
    }
    throw std::out_of_range("尚未支持的力学物性: " + property_name);
}

const std::vector<RequiredState>& MechanicsModelManager::required_states(const std::string& property_name, const std::string& model_name) const
{
    if (property_name == "material.mechanics.young_modulus")
    {
        return young_modulus_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.poisson_ratio")
    {
        return poisson_ratio_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.shear_modulus")
    {
        return shear_modulus_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.elasticity_tensor")
    {
        return elasticity_tensor_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.thermal_expansion_coef")
    {
        return thermal_expansion_coef_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.gaseous_fission_swelling")
    {
        return gaseous_fission_swelling_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.solid_fission_swelling")
    {
        return solid_fission_swelling_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.fission_swelling")
    {
        return fission_swelling_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.creep_poisson_ratio")
    {
        return creep_poisson_ratio_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.irradiation_creep_rate")
    {
        return irradiation_creep_rate_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.irradiation_creep_strain")
    {
        return irradiation_creep_strain_model_manager_.required_states(model_name);
    }
    if (property_name == "material.mechanics.irradiation_induced_strain")
    {
        return irradiation_induced_strain_model_manager_.required_states(model_name);
    }
    throw std::out_of_range("尚未支持的力学物性: " + property_name);
}

}
