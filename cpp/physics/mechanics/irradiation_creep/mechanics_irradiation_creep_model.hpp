#pragma once

#include "common/model_parameters.hpp"
#include "properties/properties_field_data.hpp"

namespace trimuse
{

class MechanicsIrradiationCreepModel
{
public:
    virtual ~MechanicsIrradiationCreepModel() = default;
    virtual VectorValue evaluate(const PropertiesFieldData& properties, std::size_t point) const = 0; // 返回计算坐标系中的 beta = C : epsilon_cr，顺序为 [11,22,33,23,13,12] beta 是辐照蠕变右端的系数，最终应力为 sigma = C : epsilon(u) - beta
};

}
