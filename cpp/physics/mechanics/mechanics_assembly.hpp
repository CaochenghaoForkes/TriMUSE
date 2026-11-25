#pragma once

#include <unordered_map>
#include "physics/common/assembly/assembly_cache.hpp"
#include "physics/common/constraint/dof_constraints.hpp"
#include "physics/mechanics/assembly/mechanics_integrator.hpp"
#include "physics/mechanics/stiffness/mechanics_stiffness_manager.hpp"
#include "physics/mechanics/thermal_expansion/mechanics_thermal_expansion_manager.hpp"
#include "physics/mechanics/fission_swelling/mechanics_fission_swelling_manager.hpp"
#include "physics/mechanics/irradiation_induced_strain/mechanics_irradiation_induced_strain_manager.hpp"
#include "physics/mechanics/irradiation_creep/mechanics_irradiation_creep_manager.hpp"
#include "physics/mechanics/source/mechanics_source_manager.hpp"
#include "physics/mechanics/boundary/mechanics_boundary_manager.hpp"
#include "physics/mechanics/interface_contact/mechanics_interface_contact_manager.hpp"
#include "physics/mechanics/interface_pressure/mechanics_interface_pressure_manager.hpp"

namespace trimuse
{

using MechanicsRegionConfigs = std::unordered_map<std::string, std::vector<MechanicsDomainConfig>>;
using MechanicsBoundaryConfigs = std::unordered_map<std::string, std::vector<MechanicsBoundaryConfig>>;
using MechanicsInterfaceConfigs = std::unordered_map<std::string, std::vector<MechanicsInterfaceConfig>>;

class MechanicsState;

class MechanicsAssembly // 汇集完整自由度上的刚度与载荷，统一处理位移约束和求解结果恢复
{
public:
    struct State // K d = f，保存约化和 Dirichlet 消元前的只读组装结果
    {
        std::shared_ptr<const mfem::SparseMatrix> matrix; // 完整自由度上的非时间导数项总矩阵 K
        std::shared_ptr<const mfem::Vector> load; // 热膨胀、裂变肿胀、辐照致应变及蠕变载荷 + 体积力载荷 + 表面与界面载荷
    };

    using Counts = std::map<std::string, int>;

    MechanicsAssembly(FemSystem& fem, TrialField& trial_field, const MechanicsRegionConfigs& regions, const MechanicsBoundaryConfigs& boundaries, const MechanicsInterfaceConfigs& interfaces);
    void mark_coupled(PropertiesSystem& properties) const; // 标记位移场依赖各个管理器依赖的属性
    bool coupled(const PropertiesSystem& properties) const; // 判断: 是否有任何一个模型的依赖属性与指定求解场耦合
    State update(const PropertiesFieldData& properties); // 更新各类系数，按变化情况刷新缓存，最后返回完整自由度上的刚度矩阵与总载荷：
    void form_system(const mfem::SparseMatrix& matrix, const mfem::Vector& load, mfem::SparseMatrix& system, mfem::Vector& system_load, mfem::Vector& solution) const; // 收集指定位移与刚体约束，再约化方程并进行 Dirichlet 消元
    void recover(const mfem::Vector& solution); // 完整位移 = P * 独立位移，将结果写入试探场
    void update_state(MechanicsState& mechanics_state) const; // 使用最近一次 update 的 C、beta 及当前试探位移恢复应变和应力，不重新组装
    const Counts& counts() const; // 返回组装次数信息表

private:
    void refresh_stiffness(const PropertiesFieldData::DomainIntegrationPointValues& weights);
    void refresh_thermal_expansion(const PropertiesFieldData::DomainIntegrationPointValues& weights);
    void refresh_fission_swelling(const PropertiesFieldData::DomainIntegrationPointValues& weights);
    void refresh_irradiation_induced_strain(const PropertiesFieldData::DomainIntegrationPointValues& weights);
    void refresh_irradiation_creep(const PropertiesFieldData::DomainIntegrationPointValues& weights);
    void refresh_source(const PropertiesFieldData::DomainIntegrationPointValues& weights);
    void refresh_interface_pressure(const PropertiesFieldData::FaceIntegrationPointValues& weights);
    void refresh_boundary(const PropertiesFieldData::FaceIntegrationPointValues& weights);
    void essential_values(std::map<int, double>& values) const; // 边界各分量的指定位移 -> 独立自由度编号与指定值

    FemSystem& fem_; // 公共有限元空间
    TrialField& trial_field_; // 试探位移场
    MechanicsIntegrator integrator_; // 力学积分器
    MechanicsStiffnessManager stiffness_manager_; // 刚度矩阵模型管理器
    MechanicsThermalExpansionManager thermal_expansion_manager_; // 热膨胀右端载荷管理器
    MechanicsFissionSwellingManager fission_swelling_manager_; // 裂变肿胀本征应变载荷管理器
    MechanicsIrradiationInducedStrainManager irradiation_induced_strain_manager_; // 辐照致应变本征应变载荷管理器
    MechanicsIrradiationCreepManager irradiation_creep_manager_; // 辐照蠕变本征应变载荷管理器
    MechanicsSourceManager source_manager_; // 体积力向量管理器
    MechanicsBoundaryManager boundary_manager_; // 边界管理器
    DofConstraints constraints_; // 持有 P，供界面连接、刚体约束、方程约化及恢复共用
    MechanicsInterfacePressureManager interface_pressure_manager_;
    MechanicsInterfaceContactManager interface_contact_manager_; // 界面接触模型管理器
    std::map<int, std::vector<int>> boundary_elements_; // 外边界物理标识 -> 原网格边界单元编号列表
    AssemblyCache<mfem::SparseMatrix> stiffness_matrix_cache_; // 刚度矩阵缓存
    AssemblyCache<mfem::Vector> thermal_expansion_load_cache_; //热膨胀载荷缓存
    AssemblyCache<mfem::Vector> fission_swelling_load_cache_; // 裂变肿胀载荷缓存
    AssemblyCache<mfem::Vector> irradiation_induced_strain_load_cache_; // 辐照致应变载荷缓存
    AssemblyCache<mfem::Vector> irradiation_creep_load_cache_; // 辐照蠕变载荷缓存
    AssemblyCache<mfem::Vector> source_load_cache_; // 体积力载荷缓存
    AssemblyCache<mfem::Vector> boundary_load_cache_; // 表面载荷缓存
    AssemblyCache<mfem::Vector> interface_pressure_load_cache_; // 界面压力载荷缓存
    State state_; // 当前完整自由度上的组装结果，包含刚度矩阵 stiffness 和总载荷 load，尚未约化或施加 Dirichlet 消元
    std::shared_ptr<const mfem::Vector> last_interface_pressure_load_cache_sum_;
    std::shared_ptr<const mfem::Vector> last_thermal_expansion_load_cache_sum_, last_fission_swelling_load_cache_sum_, last_irradiation_induced_strain_load_cache_sum_, last_irradiation_creep_load_cache_sum_, last_source_load_cache_sum_, last_boundary_load_cache_sum_; // 只有缓存指针变化时才重新组合总载荷
    Counts counts_; // 组装次数统计，贡献名称 -> 累计组装次数，按每个区域或边界分区的一次组装计数
};

}
