#include "properties/assembly/mass_transfer_coef/mass_transfer_coef_model_manager.hpp"
#include "properties/assembly/mass_transfer_coef/constant_mass_transfer_coef.hpp"
#include "properties/assembly/mass_transfer_coef/time_series_mass_transfer_coef.hpp"

namespace trimuse
{

MassTransferCoefModel::~MassTransferCoefModel() = default;

void MassTransferCoefModelManager::register_models()
{
    registry_.register_model<ConstantMassTransferCoef>("common.constant");
    registry_.register_model<TimeSeriesMassTransferCoef>("common.time_series", {"external.time"});
}

void MassTransferCoefModelManager::assign(int zone_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    zone_model_map_[zone_attribute] = registry_.registration(model_name).factory(parameters);
}

StateValue MassTransferCoefModelManager::evaluate(const PropertiesStatePoint& point) const
{
    return zone_model_map_.at(point.zone_attribute)->evaluate(point);
}

const std::vector<RequiredState>& MassTransferCoefModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
