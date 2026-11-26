#include "properties/derived/von_mises_stress/from_stress.hpp"

#include <cmath>

namespace trimuse
{

VonMisesStressFromStress::VonMisesStressFromStress(const ModelParameterMap&)
{
}

double VonMisesStressFromStress::evaluate(const PropertiesStatePoint& point) const
{
    const auto& stress = point.vector("stress");
    const double difference12 = stress[0] - stress[1];
    const double difference23 = stress[1] - stress[2];
    const double difference31 = stress[2] - stress[0];
    return std::sqrt(0.5 * (difference12 * difference12 + difference23 * difference23 + difference31 * difference31) + 3.0 * (stress[3] * stress[3] + stress[4] * stress[4] + stress[5] * stress[5])); // sigma_vm = sqrt(3/2 s:s)
}

}
