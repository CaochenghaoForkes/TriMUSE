#include "properties/material/mechanics/creep_poisson_ratio/creep_poisson_ratio_model_manager.hpp"
#include "properties/material/mechanics/creep_poisson_ratio/bison_2021.hpp"
#include "properties/material/mechanics/creep_poisson_ratio/common/constant_creep_poisson_ratio.hpp"
#include "properties/material/mechanics/creep_poisson_ratio/common/time_series_creep_poisson_ratio.hpp"

namespace trimuse
{

CreepPoissonRatioModel::~CreepPoissonRatioModel() = default;

void CreepPoissonRatioModelManager::register_models()
{
    registry_.register_model<ConstantCreepPoissonRatio>("common.constant");
    registry_.register_model<TimeSeriesCreepPoissonRatio>("common.time_series", {"external.time"});
    registry_.register_model<Bison2021CreepPoissonRatio>("buffer.bison_2021");
    registry_.register_model<Bison2021CreepPoissonRatio>("pyc.bison_2021");
}

void CreepPoissonRatioModelManager::assign(int region_attribute, const std::string& model_name, const ModelParameterMap& parameters)
{
    region_model_map_[region_attribute] = registry_.registration(model_name).factory(parameters);
}

double CreepPoissonRatioModelManager::evaluate(const PropertiesStatePoint& state_point) const
{
    return region_model_map_.at(state_point.region_attribute)->evaluate(state_point);
}

const std::vector<RequiredState>& CreepPoissonRatioModelManager::required_states(const std::string& model_name) const
{
    return registry_.registration(model_name).required_states;
}

}
