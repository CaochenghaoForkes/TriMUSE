#pragma once

#include "properties/assembly/cumulative_co_release/cumulative_co_release_model_manager.hpp"

namespace trimuse
{

class DisabledCoRelease final : public CumulativeCoReleaseModel
{
public:
    explicit DisabledCoRelease(const ModelParameterMap& parameters);
    double evaluate(const PropertiesStatePoint& point) const override;
};

}
