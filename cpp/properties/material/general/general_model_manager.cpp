#include "properties/material/general/general_model_manager.hpp"

#include <stdexcept>

namespace trimuse
{

void GeneralModelManager::register_models()
{
    initial_nuclide_mass_fractions_model_manager_.register_models();
    initial_nuclide_symbols_model_manager_.register_models();
    initial_heavy_metal_inventory_model_manager_.register_models();
    porosity_model_manager_.register_models();
    mass_density_model_manager_.register_models();
    crystallite_diameter_model_manager_.register_models();
    heavy_metal_molar_mass_model_manager_.register_models();
    bacon_anisotropy_factor_model_manager_.register_models();
    initial_bacon_anisotropy_factor_model_manager_.register_models();
}

void GeneralModelManager::assign(int region_attribute, const std::string& property_name, const std::string& model_name, const ModelParameterMap& parameters)
{
    if (property_name == "material.general.initial_nuclide_mass_fractions")
    {
        initial_nuclide_mass_fractions_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.general.initial_nuclide_symbols")
    {
        initial_nuclide_symbols_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.general.initial_heavy_metal_inventory")
    {
        initial_heavy_metal_inventory_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.general.porosity")
    {
        porosity_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.general.mass_density")
    {
        mass_density_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.general.crystallite_diameter")
    {
        crystallite_diameter_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.general.heavy_metal_molar_mass")
    {
        heavy_metal_molar_mass_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.general.bacon_anisotropy_factor")
    {
        bacon_anisotropy_factor_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    if (property_name == "material.general.initial_bacon_anisotropy_factor")
    {
        initial_bacon_anisotropy_factor_model_manager_.assign(region_attribute, model_name, parameters);
        return;
    }
    throw std::out_of_range("尚未支持的通用物性: " + property_name);
}

StateValue GeneralModelManager::evaluate(const std::string& property_name, const PropertiesStatePoint& state_point) const
{
    if (property_name == "material.general.initial_nuclide_mass_fractions")
    {
        return initial_nuclide_mass_fractions_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.general.initial_nuclide_symbols")
    {
        return initial_nuclide_symbols_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.general.initial_heavy_metal_inventory")
    {
        return initial_heavy_metal_inventory_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.general.porosity")
    {
        return porosity_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.general.mass_density")
    {
        return mass_density_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.general.crystallite_diameter")
    {
        return crystallite_diameter_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.general.heavy_metal_molar_mass")
    {
        return heavy_metal_molar_mass_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.general.bacon_anisotropy_factor")
    {
        return bacon_anisotropy_factor_model_manager_.evaluate(state_point);
    }
    if (property_name == "material.general.initial_bacon_anisotropy_factor")
    {
        return initial_bacon_anisotropy_factor_model_manager_.evaluate(state_point);
    }
    throw std::out_of_range("尚未支持的通用物性: " + property_name);
}

const std::vector<RequiredState>& GeneralModelManager::required_states(const std::string& property_name, const std::string& model_name) const
{
    if (property_name == "material.general.initial_nuclide_mass_fractions")
    {
        return initial_nuclide_mass_fractions_model_manager_.required_states(model_name);
    }
    if (property_name == "material.general.initial_nuclide_symbols")
    {
        return initial_nuclide_symbols_model_manager_.required_states(model_name);
    }
    if (property_name == "material.general.initial_heavy_metal_inventory")
    {
        return initial_heavy_metal_inventory_model_manager_.required_states(model_name);
    }
    if (property_name == "material.general.porosity")
    {
        return porosity_model_manager_.required_states(model_name);
    }
    if (property_name == "material.general.mass_density")
    {
        return mass_density_model_manager_.required_states(model_name);
    }
    if (property_name == "material.general.crystallite_diameter")
    {
        return crystallite_diameter_model_manager_.required_states(model_name);
    }
    if (property_name == "material.general.heavy_metal_molar_mass")
    {
        return heavy_metal_molar_mass_model_manager_.required_states(model_name);
    }
    if (property_name == "material.general.bacon_anisotropy_factor")
    {
        return bacon_anisotropy_factor_model_manager_.required_states(model_name);
    }
    if (property_name == "material.general.initial_bacon_anisotropy_factor")
    {
        return initial_bacon_anisotropy_factor_model_manager_.required_states(model_name);
    }
    throw std::out_of_range("尚未支持的通用物性: " + property_name);
}

}
