#include "properties/derived/max_principal_stress/from_stress.hpp"

#include <mfem.hpp>

namespace trimuse
{

MaxPrincipalStressFromStress::MaxPrincipalStressFromStress(const ModelParameterMap&)
{
}

double MaxPrincipalStressFromStress::evaluate(const PropertiesStatePoint& point) const
{
    const auto& stress = point.vector("stress");
    const double entries[3][3] = {{stress[0], stress[5], stress[4]}, {stress[5], stress[1], stress[3]}, {stress[4], stress[3], stress[2]}};
    const mfem::DenseMatrix tensor(entries);
    double principal[3], directions[9];
    tensor.CalcEigenvalues(principal, directions); // MFEM 按升序返回三个主应力
    return principal[2]; // 保留拉压符号，不取绝对值
}

}
