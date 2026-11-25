#include "properties/material/general/burnup/burnup_model_manager.hpp"
#include "properties/material/general/burnup/common/constant_burnup.hpp"

#include "properties/material/general/burnup/common/time_series_burnup.hpp"
#include "properties/material/general/burnup/common/from_fima.hpp"

namespace trimuse
{

BurnupModel::~BurnupModel() = default;

void BurnupModelManager::register_models()
{
    registry_.register_model<ConstantBurnup>("common.constant");
    registry_.register_model<TimeSeriesBurnup>("common.time_series", {"external.time"});
    registry_.register_model<BurnupFromFima>("common.from_fima", {"derived.burnup_fima_fraction", "external.energy_per_fission", "material.general.heavy_metal_molar_mass"});
}

void BurnupModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

double BurnupModelManager::evaluate(const PropertiesStatePoint& state_point) const
{
    return region_model_map_.at(state_point.region_attribute)->evaluate(state_point);
}

const std::vector<RequiredState>& BurnupModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
