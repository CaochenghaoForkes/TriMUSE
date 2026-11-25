#pragma once

#include "properties/material/mechanics/creep_poisson_ratio/creep_poisson_ratio_model_manager.hpp"
#include "properties/common/time_series.hpp"

namespace trimuse
{

class TimeSeriesCreepPoissonRatio final : public CreepPoissonRatioModel, private TimeSeriesModel
{
public:
    explicit TimeSeriesCreepPoissonRatio(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
