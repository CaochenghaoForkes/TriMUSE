#include "properties/derived/radial_stress/from_stress.hpp"

namespace trimuse
{

RadialStressFromStress::RadialStressFromStress(const ModelParameterMap&)
{
}

double RadialStressFromStress::evaluate(const PropertiesStatePoint& point) const
{
    const auto& stress = point.vector("stress");
    const auto& transform = point.elasticity_tensor("precomputed.tensor_transform_inverse");
    double value = 0.0;
    for (int component = 0; component < 6; ++component)
    {
        value += transform.data[0][component] * stress[component]; // sigma_local = T⁻¹ sigma_global，取局部方向 0 的正应力
    }
    return value;
}

}
