#pragma once

#include "physics/mechanics/irradiation_creep/mechanics_irradiation_creep_model.hpp"

namespace trimuse
{

class LinearIrradiationCreep final : public MechanicsIrradiationCreepModel
{
public:
    explicit LinearIrradiationCreep(const ModelParameterMap&);
    VectorValue evaluate(const PropertiesFieldData& properties, std::size_t point) const override; // 取得求积点 point 上向量 beta_cr = C : epsilon_cr，全局六分量张量
};

}
