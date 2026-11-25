#pragma once

#include "properties/material/general/burnup/burnup_model_manager.hpp"

namespace trimuse
{

class BurnupFromFima final : public BurnupModel
{
public:
    explicit BurnupFromFima(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
