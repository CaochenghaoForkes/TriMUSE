#include "properties/material/mechanics/irradiation_creep_strain/common/from_irradiation_creep_rate.hpp"

namespace trimuse
{

FromIrradiationCreepRate::FromIrradiationCreepRate(const ModelParameterMap& parameters)
    :
    initial_value_(std::get<VectorValue>(parameters.at("initial_value")))
{
}

VectorValue FromIrradiationCreepRate::evaluate(const PropertiesStatePoint& point) const
{
    VectorValue strain = point.previous_value ? std::get<VectorValue>(*point.previous_value) : initial_value_;
    const auto& rate = point.vector("material.mechanics.irradiation_creep_rate");
    const double time_step = point.scalar("external.time_step");
    for (int i = 0; i < 6; ++i)
    {
        strain[i] += time_step * rate[i]; // 始终从上一时间步已接受应变计算，迭代中不重复累加
    }
    return strain;
}

}
