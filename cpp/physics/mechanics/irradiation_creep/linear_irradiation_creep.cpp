#include "physics/mechanics/irradiation_creep/linear_irradiation_creep.hpp"
#include "common/matrix_multiply.hpp"

namespace trimuse
{

LinearIrradiationCreep::LinearIrradiationCreep(const ModelParameterMap&)
{
}

VectorValue LinearIrradiationCreep::evaluate(const PropertiesFieldData& properties, std::size_t point) const
{
    const auto& strain = std::get<VectorValue>(properties.domain_integration_point_values.at("material.mechanics.irradiation_creep_strain")[point].value()); // 已在全局求解坐标系中，顺序为 [11,22,33,23,13,12]
    const auto& elasticity = std::get<ElasticityTensorValue>(properties.domain_integration_point_values.at("material.mechanics.elasticity_tensor")[point].value());
    const double global_strain[6][1] = {{strain[0]}, {strain[1]}, {strain[2]}, {strain[3]}, {strain[4]}, {strain[5]}};
    double creep_load[6][1];
    matrix_multiply(elasticity.data, global_strain, creep_load); // beta_cr = C epsilon_cr，直接使用全局张量应变
    return {creep_load[0][0], creep_load[1][0], creep_load[2][0], creep_load[3][0], creep_load[4][0], creep_load[5][0]};
}

}
