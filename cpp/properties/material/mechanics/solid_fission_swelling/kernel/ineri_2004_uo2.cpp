#include "properties/material/mechanics/solid_fission_swelling/kernel/ineri_2004_uo2.hpp"

namespace trimuse
{

Ineri2004Uo2SolidFissionSwelling::Ineri2004Uo2SolidFissionSwelling(const ModelParameterMap& parameters)
    :
    initial_value_(std::get<double>(parameters.at("initial_value")))
{
}

double Ineri2004Uo2SolidFissionSwelling::evaluate(const PropertiesStatePoint& point) const
{
    const double previous = point.previous_value ? std::get<double>(*point.previous_value) : initial_value_;
    const auto& previous_burnup = point.previous_values.at("material.general.burnup");
    if (!previous_burnup)
    {
        return previous; // 初始化不把已有燃耗重复计为本步肿胀
    }
    const double increment = (point.scalar("material.general.burnup") - std::get<double>(*previous_burnup)) / 8.64e10; // J/kgHM -> GWd/tHM
    constexpr double rate = 0.06; // % / (GWd/tHM)
    return previous + rate * increment / 100.0; // 累计无量纲体积应变，以已接受旧值为起点，不在迭代中重复累加
}

}
