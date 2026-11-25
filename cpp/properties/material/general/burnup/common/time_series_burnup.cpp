#include "properties/material/general/burnup/common/time_series_burnup.hpp"

namespace trimuse
{

TimeSeriesBurnup::TimeSeriesBurnup(const ModelParameterMap& parameters)
    :
    TimeSeriesModel(parameters)
{
}

double TimeSeriesBurnup::evaluate(const PropertiesStatePoint& point) const
{
    return std::get<double>(TimeSeriesModel::evaluate(point));
}

}
