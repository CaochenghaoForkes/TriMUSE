#pragma once

#include "properties/assembly/fast_neutron_fluence/fast_neutron_fluence_model_manager.hpp"

namespace trimuse
{

class AccumulateFromFastNeutronFlux final : public FastNeutronFluenceModel
{
public:
    explicit AccumulateFromFastNeutronFlux(const ModelParameterMap& parameters);
    StateValue evaluate(const PropertiesStatePoint& point) const override;

private:
    double initial_value_;
};

}
