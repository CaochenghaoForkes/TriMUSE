#include "properties/material/general/initial_nuclide_symbols/initial_nuclide_symbols_model_manager.hpp"
#include "properties/material/general/initial_nuclide_symbols/constant_initial_nuclide_symbols.hpp"

namespace trimuse
{

InitialNuclideSymbolsModel::~InitialNuclideSymbolsModel() = default;

void InitialNuclideSymbolsModelManager::register_models()
{
    registry_.register_model<ConstantInitialNuclideSymbols>("common.constant");
}

void InitialNuclideSymbolsModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

StateValue InitialNuclideSymbolsModelManager::evaluate(const PropertiesStatePoint& point) const
{
    return region_model_map_.at(point.region_attribute)->evaluate(point);
}

const std::vector<RequiredState>& InitialNuclideSymbolsModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
