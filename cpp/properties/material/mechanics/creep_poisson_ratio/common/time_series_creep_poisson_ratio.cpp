#include "properties/material/mechanics/creep_poisson_ratio/common/time_series_creep_poisson_ratio.hpp"

namespace trimuse
{

TimeSeriesCreepPoissonRatio::TimeSeriesCreepPoissonRatio(const ModelParameterMap& parameters)
    :
    TimeSeriesModel(parameters)
{
}

double TimeSeriesCreepPoissonRatio::evaluate(const PropertiesStatePoint& point) const
{
    return std::get<double>(TimeSeriesModel::evaluate(point));
}

}
