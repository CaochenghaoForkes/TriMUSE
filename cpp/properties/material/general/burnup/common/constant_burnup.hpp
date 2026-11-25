#pragma once

#include "properties/material/general/burnup/burnup_model_manager.hpp"
#include "properties/common/constant.hpp"

namespace trimuse
{

class ConstantBurnup final : public BurnupModel, private ConstantModel
{
public:
    explicit ConstantBurnup(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
