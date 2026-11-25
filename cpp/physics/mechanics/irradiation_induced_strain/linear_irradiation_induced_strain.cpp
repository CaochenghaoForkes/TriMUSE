#include "physics/mechanics/irradiation_induced_strain/linear_irradiation_induced_strain.hpp"
#include "common/matrix_multiply.hpp"

namespace trimuse
{

LinearIrradiationInducedStrain::LinearIrradiationInducedStrain(const ModelParameterMap&)
{
}

VectorValue LinearIrradiationInducedStrain::evaluate(const PropertiesFieldData& properties, std::size_t point) const
{
    const auto& strain = std::get<VectorValue>(properties.domain_integration_point_values.at("material.mechanics.irradiation_induced_strain")[point].value()); // 累计径向、切向线应变，直接使用，不除以 3
    const auto& transform = std::get<ElasticityTensorValue>(properties.domain_integration_point_values.at("precomputed.tensor_transform")[point].value());
    const auto& elasticity = std::get<ElasticityTensorValue>(properties.domain_integration_point_values.at("material.mechanics.elasticity_tensor")[point].value());
    const double local_strain[6][1] = {{strain[0]}, {strain[1]}, {strain[1]}, {0.0}, {0.0}, {0.0}};
    double global_strain[6][1], irradiation_load[6][1];
    matrix_multiply(transform.data, local_strain, global_strain); // epsilon_irr,global = T epsilon_irr,local
    matrix_multiply(elasticity.data, global_strain, irradiation_load); // beta_irr = C epsilon_irr
    return {irradiation_load[0][0], irradiation_load[1][0], irradiation_load[2][0], irradiation_load[3][0], irradiation_load[4][0], irradiation_load[5][0]};
}

}
