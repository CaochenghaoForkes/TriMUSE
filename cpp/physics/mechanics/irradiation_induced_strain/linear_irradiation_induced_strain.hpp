#pragma once

#include "physics/mechanics/irradiation_induced_strain/mechanics_irradiation_induced_strain_model.hpp"

namespace trimuse
{

class LinearIrradiationInducedStrain final : public MechanicsIrradiationInducedStrainModel
{
public:
    explicit LinearIrradiationInducedStrain(const ModelParameterMap&);
    VectorValue evaluate(const PropertiesFieldData& properties, std::size_t point) const override; // 取得求积点 point 上向量 \sigma_{sw,global} = C:\varepsilon_{sw,global}
};

}
