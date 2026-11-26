#include "properties/derived/tangential_stress_2/from_stress.hpp"

namespace trimuse
{

TangentialStress2FromStress::TangentialStress2FromStress(const ModelParameterMap&)
{
}

double TangentialStress2FromStress::evaluate(const PropertiesStatePoint& point) const
{
    const auto& stress = point.vector("stress");
    const auto& transform = point.elasticity_tensor("precomputed.tensor_transform_inverse");
    double value = 0.0;
    for (int component = 0; component < 6; ++component)
    {
        value += transform.data[2][component] * stress[component]; // sigma_local = T⁻¹ sigma_global，取局部方向 2 的正应力
    }
    return value;
}

}
