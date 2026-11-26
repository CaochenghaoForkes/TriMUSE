#include "common/scalar_face_reconstruction.hpp"

#include <stdexcept>
#include <string>

namespace trimuse
{

ScalarFaceReconstruction::ScalarFaceReconstruction(const FemSystem& fem, const PropertiesFieldData::DomainIntegrationPointValues& weights)
    :
    fem_(fem),
    weights_(weights)
{
}

const ScalarFaceReconstruction::FaceMapping& ScalarFaceReconstruction::face_mapping(int face, int side, int order)
{
    const auto key = std::make_tuple(face, side, order); // 按“面片、侧、阶次”缓存
    const auto cached = face_mappings_.find(key);
    if (cached != face_mappings_.end())
    {
        return cached->second;
    }
    const auto& mesh = fem_.mesh_data().mfem_mesh();
    mfem::FaceElementTransformations transformation;
    mfem::IsoparametricTransformation first, second;
    mesh.GetFaceElementTransformations(face, transformation, first, second);
    const int element = side == 0 ? transformation.Elem1No : transformation.Elem2No;
    const auto* domain_rule = fem_.domain_quadrature_rule(mesh.GetElementBaseGeometry(element));
    const auto* face_rule = fem_.boundary_quadrature_rule(transformation.GetGeometryType());
    const std::size_t offset = fem_.domain_quadrature_offset(element);
    mfem::H1_FECollection collection(order, mesh.Dimension()); // 由 MFEM 确定基函数和规模
    const auto* finite_element = collection.FiniteElementForGeometry(mesh.GetElementBaseGeometry(element));
    const int count = finite_element->GetDof();
    if (domain_rule->GetNPoints() < count)
    {
        throw std::invalid_argument("界面重构求积点不足：阶次 " + std::to_string(order) + "，域求积点数 " + std::to_string(domain_rule->GetNPoints()) + "，重构系数数 " + std::to_string(count) + "，请提高域求积阶次");
    }
    mfem::DenseMatrix mass(count), weighted_basis(count, domain_rule->GetNPoints()), projection(count, domain_rule->GetNPoints());
    mfem::Vector basis(count);
    mass = 0.0;
    for (int q = 0; q < domain_rule->GetNPoints(); ++q)
    {
        finite_element->CalcShape(domain_rule->IntPoint(q), basis); // 域内、面上的基函数统一由 CalcShape() 计算
        const double weight = std::get<double>(weights_[offset + q].value());
        mfem::AddMult_a_VVt(weight, basis, mass); // M = Bᵀ W B
        for (int i = 0; i < count; ++i)
        {
            weighted_basis(i, q) = weight * basis[i]; // 右端与标量数值无关的部分 Bᵀ W
        }
    }
    mfem::DenseMatrixInverse inverse(mass);
    inverse.Mult(weighted_basis, projection); // 求解 M P = Bᵀ W，得到 P = M⁻¹ Bᵀ W
    mfem::DenseMatrix face_basis(face_rule->GetNPoints(), count);
    for (int q = 0; q < face_rule->GetNPoints(); ++q)
    {
        transformation.SetAllIntPoints(&face_rule->IntPoint(q));
        const auto& point = side == 0 ? transformation.GetElement1IntPoint() : transformation.GetElement2IntPoint();
        finite_element->CalcShape(point, basis); // 先把面上的参考坐标映射到所选侧的参考域单元，再计算同一套基函数
        for (int i = 0; i < count; ++i)
        {
            face_basis(q, i) = basis[i]; // E：面求积点映射到指定侧参考单元后的基函数值
        }
    }
    FaceMapping mapping{offset, mfem::DenseMatrix(face_rule->GetNPoints(), domain_rule->GetNPoints())};
    mfem::Mult(face_basis, projection, mapping.matrix); // H = E M⁻¹ Bᵀ W，最终只缓存 H 和域求积点偏移
    return face_mappings_.emplace(key, std::move(mapping)).first->second;
}

std::vector<double> ScalarFaceReconstruction::evaluate(const PropertiesFieldData::DomainIntegrationPointValues& values, int face, int side, int order)
{
    const auto& mapping = face_mapping(face, side, order);
    mfem::Vector domain_values(mapping.matrix.Width()), face_values(mapping.matrix.Height());
    for (int q = 0; q < domain_values.Size(); ++q)
    {
        domain_values[q] = std::get<double>(values[mapping.offset + q].value());
    }
    mapping.matrix.Mult(domain_values, face_values); // 同一映射可直接作用于不同属性和不同时刻的标量数组
    return std::vector<double>(face_values.GetData(), face_values.GetData() + face_values.Size());
}

}
