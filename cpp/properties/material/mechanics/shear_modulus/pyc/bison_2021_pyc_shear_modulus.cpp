#include "properties/material/mechanics/shear_modulus/pyc/bison_2021_pyc_shear_modulus.hpp"

namespace trimuse
{

Bison2021PycShearModulus::Bison2021PycShearModulus(const ModelParameterMap&)
{
}

double Bison2021PycShearModulus::evaluate(const PropertiesStatePoint& state_point) const
{
    const auto& young = state_point.vector("material.mechanics.young_modulus"); // [Er, Et]，单位 Pa
    const auto& poisson = state_point.vector("material.mechanics.poisson_ratio"); // [nu_rt, nu_tt]
    const double nu_tr = poisson[0] * young[1] / young[0]; // 由弹性互易关系确定
    const double average_young = (young[0] + 2.0 * young[1]) / 3.0;
    const double average_poisson = (poisson[0] + poisson[1] + nu_tr) / 3.0;
    return average_young / (2.0 * (1.0 + average_poisson)); // BISON 对径向–切向剪切模量的近似，单位 Pa
}

}
