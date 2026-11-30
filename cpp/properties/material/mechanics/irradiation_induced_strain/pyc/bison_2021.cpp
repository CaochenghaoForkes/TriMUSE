#include "properties/material/mechanics/irradiation_induced_strain/pyc/bison_2021.hpp"
#include "common/linear_interpolation.hpp"

#include <cmath>

namespace trimuse
{

Bison2021PycIrradiationInducedStrain::Bison2021PycIrradiationInducedStrain(const ModelParameterMap& parameters)
    :
    initial_value_(std::get<double>(parameters.at("initial_value")))
{
}

VectorValue Bison2021PycIrradiationInducedStrain::evaluate(const PropertiesStatePoint& point) const
{
    VectorValue strain = point.previous_value ? std::get<VectorValue>(*point.previous_value) : VectorValue{initial_value_, initial_value_};
    const auto& previous_fluence = point.previous_values.at("assembly.fast_neutron_fluence");
    if (!previous_fluence)
    {
        return strain; // 初始化只填写初始线应变，不补算已有注量对应的历史
    }
    const double temperature = 0.5 * (point.scalar("temperature") + std::get<double>(*point.previous_values.at("temperature"))) - 273.15; // 步中温度，K -> °C
    const double density = 0.5 * (point.scalar("material.general.mass_density") + std::get<double>(*point.previous_values.at("material.general.mass_density"))) / 1000.0; // 步中密度，kg/m³ -> g/cm³
    const double baf = 0.5 * (point.scalar("material.general.bacon_anisotropy_factor") + std::get<double>(*point.previous_values.at("material.general.bacon_anisotropy_factor"))); // 步中当前 BAF
    const double fluence = point.scalar("assembly.fast_neutron_fluence") / 1e25;
    const double old_fluence = std::get<double>(*previous_fluence) / 1e25;
    static const std::vector<double> temperatures{600.0, 1032.0, 1350.0};
    static const std::vector<std::vector<double>> baf_nodes{{1.0, 1.0212, 1.0488, 1.0769, 1.1746, 1.2787}, {1.0, 1.0303, 1.0769, 1.1250, 1.2258, 1.3333}};
    static const std::vector<std::vector<std::vector<std::vector<double>>>> coefficients{ // 径向/切向 -> 温度 -> a₁～a₄ -> BAF 节点，百分应变系数
        {
            {
                {-1.24080, -1.10640, -0.94333, -0.78045, -0.15714, 0.40265},
                {0.00175, -0.03128, -0.03589, -0.02975, -0.14889, -0.16501},
                {0.08533, 0.09184, 0.08184, 0.06655, 0.07546, 0.03676},
                {-0.01253, -0.01220, -0.00958, -0.00626, -0.00293, 0.00706}
            },
            {
                {-1.52390, -2.07520, -2.00470, -1.81690, -1.18540, -0.45900},
                {0.13048, 1.37845, 1.30380, 1.10850, 0.64995, 0.51172},
                {0.06299, -0.48993, -0.37280, -0.23868, 0.01380, -0.03245},
                {-0.01072, 0.06602, 0.04538, 0.02484, -0.01284, -0.00142}
            },
            {
                {-1.42840, -1.54330, -1.49640, -0.89522, 1.20930, 3.71620},
                {-0.19563, 0.59804, 1.16621, 0.80331, -0.53861, -2.70420},
                {0.18991, -0.09997, -0.30106, -0.09009, 0.43114, 1.17990},
                {-0.02591, 0.00978, 0.03475, 0.00467, -0.05590, -0.13910}
            }
        },
        {
            {
                {-1.24080, -1.38550, -1.46790, -1.64660, -1.84990, -2.19190},
                {0.00175, 0.05307, -0.02836, 0.03928, -0.09358, 0.02675},
                {0.08533, 0.07620, 0.12139, 0.10067, 0.18119, 0.15352},
                {-0.01253, -0.01245, -0.01948, -0.01764, -0.03036, -0.02972}
            },
            {
                {-1.52390, -1.57590, -1.32200, -1.18700, -0.96963, -0.81239},
                {0.13048, 0.09019, -0.51928, -0.90635, -1.59110, -2.20760},
                {0.06299, 0.05306, 0.27603, 0.41046, 0.64689, 0.88496},
                {-0.01072, -0.00815, -0.03465, -0.05067, -0.07682, -0.10457}
            },
            {
                {-1.42840, -2.24680, -2.82930, -3.25550, -4.44780, -5.67140},
                {-0.19563, 0.48243, 0.76088, 0.90423, 1.60320, 2.41920},
                {0.18991, -0.07687, -0.22314, -0.33175, -0.58683, -0.86155},
                {-0.02591, 0.00464, 0.02431, 0.04329, 0.07458, 0.10668}
            }
        }
    };
    static const std::vector<double> densities{1.0, 1.2, 1.4, 1.5, 1.6, 1.8, 1.9, 1.96, 2.0};
    static const std::vector<double> isotropic_strains{-16.15, -13.11, -9.98, -8.93, -6.97, -4.42, -3.41, -2.75, -2.33};
    static const std::vector<double> strain_differences{0.0, 0.5, 1.1, 1.65, 2.45, 6.305, 7.9, 9.6, 11.1};
    const double mu = LinearInterpolator::evaluate(densities, isotropic_strains, density, true) / -2.75;
    const double nu = LinearInterpolator::evaluate(densities, strain_differences, density, true) / 9.6;
    for (std::size_t component = 0; component < 2; ++component)
    {
        for (std::size_t i = 0; i < 4; ++i)
        {
            std::vector<double> directional_coefficients, isotropic_coefficients;
            for (std::size_t j = 0; j < temperatures.size(); ++j)
            {
                const auto& row = coefficients[component][j][i];
                directional_coefficients.push_back(LinearInterpolator::evaluate(baf_nodes[component], row, baf)); // BAF 表外取端点值
                isotropic_coefficients.push_back(row[0]); // BAF = 1 的各向同性系数
            }
            const double directional = LinearInterpolator::evaluate(temperatures, directional_coefficients, temperature, true);
            const double isotropic = LinearInterpolator::evaluate(temperatures, isotropic_coefficients, temperature, true);
            const double coefficient = mu * isotropic + nu * (directional - isotropic);
            strain[component] += 1e-2 * coefficient * (std::pow(fluence, i + 1) - std::pow(old_fluence, i + 1)); // 步中条件下多项式作差，百分应变转为无量纲线应变
        }
    }
    return strain; // [径向线应变, 切向线应变]，不除以 3
}

}
