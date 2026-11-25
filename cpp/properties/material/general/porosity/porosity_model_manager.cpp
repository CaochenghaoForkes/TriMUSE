#include "properties/material/general/porosity/porosity_model_manager.hpp"
#include "properties/material/general/porosity/common/constant_porosity.hpp"
#include "properties/material/general/porosity/common/time_series_porosity.hpp"
#include "properties/material/general/porosity/buffer/default_buffer_porosity.hpp"
#include "properties/material/general/porosity/pyc/default_pyc_porosity.hpp"

namespace trimuse
{

PorosityModel::~PorosityModel() = default;

void PorosityModelManager::register_models()
{
    registry_.register_model<DefaultBufferPorosity>("buffer.default");
    registry_.register_model<DefaultPycPorosity>("pyc.default");
    registry_.register_model<ConstantPorosity>("common.constant");
    registry_.register_model<TimeSeriesPorosity>("common.time_series", {"external.time"});
}

void PorosityModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

double PorosityModelManager::evaluate(const PropertiesStatePoint& state_point) const
{
    return region_model_map_.at(state_point.region_attribute)->evaluate(state_point);
}

const std::vector<RequiredState>& PorosityModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
