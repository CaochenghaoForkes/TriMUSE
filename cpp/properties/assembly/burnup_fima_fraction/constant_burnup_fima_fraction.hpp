#pragma once

#include "properties/assembly/burnup_fima_fraction/burnup_fima_fraction_model_manager.hpp"
#include "properties/common/constant.hpp"

namespace trimuse
{

class ConstantBurnupFimaFraction final : public BurnupFimaFractionModel, private ConstantModel
{
public:
    explicit ConstantBurnupFimaFraction(const ModelParameterMap& parameters);
    StateValue evaluate(const PropertiesStatePoint& point) const override;
};

}
