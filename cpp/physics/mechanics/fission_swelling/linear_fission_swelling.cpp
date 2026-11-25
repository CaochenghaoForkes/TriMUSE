#include "physics/mechanics/fission_swelling/linear_fission_swelling.hpp"
#include "common/matrix_multiply.hpp"

namespace trimuse
{

LinearFissionSwelling::LinearFissionSwelling(const ModelParameterMap&)
{
}

VectorValue LinearFissionSwelling::evaluate(const PropertiesFieldData& properties, std::size_t point) const
{
    const double swelling = std::get<double>(properties.domain_integration_point_values.at("material.mechanics.fission_swelling")[point].value()) / 3.0; // 累计体积应变转为各向同性线应变
    const auto& transform = std::get<ElasticityTensorValue>(properties.domain_integration_point_values.at("precomputed.tensor_transform")[point].value());
    const auto& elasticity = std::get<ElasticityTensorValue>(properties.domain_integration_point_values.at("material.mechanics.elasticity_tensor")[point].value());
    const double local_strain[6][1] = {{swelling}, {swelling}, {swelling}, {0.0}, {0.0}, {0.0}};
    double global_strain[6][1], swelling_load[6][1];
    matrix_multiply(transform.data, local_strain, global_strain); // epsilon_sw,global = T epsilon_sw,local
    matrix_multiply(elasticity.data, global_strain, swelling_load); // beta_sw = C epsilon_sw
    return {swelling_load[0][0], swelling_load[1][0], swelling_load[2][0], swelling_load[3][0], swelling_load[4][0], swelling_load[5][0]};
}

}
