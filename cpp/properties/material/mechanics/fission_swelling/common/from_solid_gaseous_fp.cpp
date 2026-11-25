#include "properties/material/mechanics/fission_swelling/common/from_solid_gaseous_fp.hpp"

namespace trimuse
{

FissionSwellingFromSolidGaseousFp::FissionSwellingFromSolidGaseousFp(const ModelParameterMap&)
{
}

double FissionSwellingFromSolidGaseousFp::evaluate(const PropertiesStatePoint& point) const
{
    return point.scalar("material.mechanics.solid_fission_swelling") + point.scalar("material.mechanics.gaseous_fission_swelling"); // 累计总体积应变，无量纲
}

}
