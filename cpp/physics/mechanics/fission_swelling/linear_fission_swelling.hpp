#pragma once

#include "physics/mechanics/fission_swelling/mechanics_fission_swelling_model.hpp"

namespace trimuse
{

class LinearFissionSwelling final : public MechanicsFissionSwellingModel
{
public:
    explicit LinearFissionSwelling(const ModelParameterMap&);
    VectorValue evaluate(const PropertiesFieldData& properties, std::size_t point) const override; // 取得求积点 point 上向量 \sigma_{sw,global} = C:\varepsilon_{sw,global}
};

}
