#pragma once

#include <map>
#include <tuple>
#include <vector>

#include "fem/fem_system.hpp"
#include "properties/properties_field_data.hpp"

namespace trimuse
{

class ScalarFaceReconstruction // 缓存指定阶次加权重构对应的域求积点到面求积点映射，供不同标量数组共用
{
public:
    ScalarFaceReconstruction(const FemSystem& fem, const PropertiesFieldData::DomainIntegrationPointValues& weights); // 引用固定网格和初始域积分权重，求积规则须足以确定指定阶次的多项式
    std::vector<double> evaluate(const PropertiesFieldData::DomainIntegrationPointValues& values, int face, int side, int order); // 返回指定侧的全部面求积点值，side 对应 MFEM 两侧编号，外边界仅使用 0

private:
    struct FaceMapping
    {
        std::size_t offset; // 相邻单元首个域求积点在全域数组中的下标
        mfem::DenseMatrix matrix; // H：面求积点编号 -> 相邻单元域求积点编号
    };

    const FaceMapping& face_mapping(int face, int side, int order); // 首次访问时建立 H，后续跨属性、跨时间步复用

    const FemSystem& fem_;
    const PropertiesFieldData::DomainIntegrationPointValues& weights_;
    std::map<std::tuple<int, int, int>, FaceMapping> face_mappings_; // {面编号,侧编号,重构阶次} -> 固定映射，不保存标量值或重构系数
};

}
