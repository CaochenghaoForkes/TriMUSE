#include "properties/material/mechanics/young_modulus/sic/bison_2021_sic_young_modulus.hpp"
#include "common/linear_interpolation.hpp"

namespace trimuse
{

Bison2021SicYoungModulus::Bison2021SicYoungModulus(const ModelParameterMap&)
{
}

VectorValue Bison2021SicYoungModulus::evaluate(const PropertiesStatePoint& point) const
{
    const double temperature_celsius = point.scalar("temperature") - 273.15;
    static const std::vector<double> temperatures{25.0, 940.0, 1215.0, 1600.0};
    static const std::vector<double> moduli{428e9, 375e9, 340e9, 198e9}; // Pa，BISON Miller 模型的 SiC 温度插值表
    const double modulus = LinearInterpolator::evaluate(temperatures, moduli, temperature_celsius); // 表内线性插值，表外保持端点值
    return {modulus, modulus}; // 各向同性 Er = Et
}

}
