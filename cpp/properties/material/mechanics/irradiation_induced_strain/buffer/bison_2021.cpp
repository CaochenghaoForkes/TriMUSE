#include "properties/material/mechanics/irradiation_induced_strain/buffer/bison_2021.hpp"
#include "common/linear_interpolation.hpp"

#include <array>
#include <cmath>

namespace trimuse
{

Bison2021BufferIrradiationInducedStrain::Bison2021BufferIrradiationInducedStrain(const ModelParameterMap& parameters)
    :
    initial_value_(std::get<double>(parameters.at("initial_value")))
{
}

VectorValue Bison2021BufferIrradiationInducedStrain::evaluate(const PropertiesStatePoint& point) const
{
    const VectorValue previous = point.previous_value ? std::get<VectorValue>(*point.previous_value) : VectorValue{initial_value_, initial_value_};
    const auto& previous_fluence = point.previous_values.at("assembly.fast_neutron_fluence");
    if (!previous_fluence)
    {
        return previous; // 初始化只填写初始线应变，不补算已有注量对应的历史
    }
    const double temperature = 0.5 * (point.scalar("temperature") + std::get<double>(*point.previous_values.at("temperature"))) - 273.15; // 步中平均温度，K -> °C
    const double density = 0.5 * (point.scalar("material.general.mass_density") + std::get<double>(*point.previous_values.at("material.general.mass_density"))) / 1000.0; // 步中平均密度，kg/m³ -> g/cm³
    const double fluence = point.scalar("assembly.fast_neutron_fluence") / 1e25;
    const double old_fluence = std::get<double>(*previous_fluence) / 1e25; // E > 0.18 MeV 的归一化快中子注量
    static const std::vector<double> temperatures{600.0, 1032.0, 1350.0};
    static const std::array<std::vector<double>, 4> coefficients{{{-1.24080, -1.52390, -1.42840}, {0.00175, 0.13048, -0.19563}, {0.08533, 0.06299, 0.18991}, {-0.01253, -0.01072, -0.02591}}}; // BISON 2021 表 3，百分应变多项式系数
    static const std::vector<double> densities{1.0, 1.2, 1.4, 1.5, 1.6, 1.8, 1.9, 1.96, 2.0};
    static const std::vector<double> density_strains{-16.15, -13.11, -9.98, -8.93, -6.97, -4.42, -3.41, -2.75, -2.33};
    const double multiplier = LinearInterpolator::evaluate(densities, density_strains, density, true) / -2.75;
    double increment = 0.0;
    for (std::size_t i = 0; i < coefficients.size(); ++i)
    {
        const double coefficient = LinearInterpolator::evaluate(temperatures, coefficients[i], temperature, true);
        increment += coefficient * (std::pow(fluence, i + 1) - std::pow(old_fluence, i + 1)); // P(phi_new; Tmid,rhomid) - P(phi_old; Tmid,rhomid)
    }
    increment *= 1e-2 * multiplier; // 百分应变 -> 无量纲线应变，不除以 3
    return {previous[0] + increment, previous[1] + increment}; // 以已接受应变为起点，迭代中不重复累加
}

}
