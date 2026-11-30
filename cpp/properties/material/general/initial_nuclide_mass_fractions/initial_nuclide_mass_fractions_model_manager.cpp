#include "properties/material/general/initial_nuclide_mass_fractions/initial_nuclide_mass_fractions_model_manager.hpp"
#include "properties/material/general/initial_nuclide_mass_fractions/constant_initial_nuclide_mass_fractions.hpp"

namespace trimuse
{

InitialNuclideMassFractionsModel::~InitialNuclideMassFractionsModel() = default;

void InitialNuclideMassFractionsModelManager::register_models()
{
    registry_.register_model<ConstantInitialNuclideMassFractions>("common.constant");
}

void InitialNuclideMassFractionsModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

StateValue InitialNuclideMassFractionsModelManager::evaluate(const PropertiesStatePoint& point) const
{
    return region_model_map_.at(point.region_attribute)->evaluate(point);
}

const std::vector<RequiredState>& InitialNuclideMassFractionsModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
