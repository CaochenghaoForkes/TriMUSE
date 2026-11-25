#pragma once

#include "properties/material/general/burnup/burnup_model_manager.hpp"
#include "properties/common/time_series.hpp"

namespace trimuse
{

class TimeSeriesBurnup final : public BurnupModel, private TimeSeriesModel
{
public:
    explicit TimeSeriesBurnup(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
