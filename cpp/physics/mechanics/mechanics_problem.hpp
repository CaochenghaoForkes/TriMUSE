#pragma once

#include "physics/mechanics/mechanics_assembly.hpp"
#include "physics/mechanics/mechanics_state.hpp"
#include "output/output_manager.hpp"
#include "solver/solver_system.hpp"

namespace trimuse
{

class MechanicsProblem // 调度准静态力学平衡求解，按属性耦合关系执行 Picard 迭代
{
public:
    MechanicsProblem(FemSystem& fem, RegionFieldData& accepted_displacement, PropertiesSystem& properties, SolverSystem& solver, OutputManager& output_manager, const MechanicsRegionConfigs& regions, const MechanicsBoundaryConfigs& boundaries, const MechanicsInterfaceConfigs& interfaces);
    void mark_coupled(); // 全部属性依赖准备完成后，登记当前方程的耦合关系
    void solve(); // 按当前温度、属性和载荷求解平衡，提交位移与求积点状态，并记录求解信息
    const MechanicsState::Values& accepted_state() const; // 已接受的求积点总应变与应力，只读访问
    const MechanicsAssembly::Counts& assembly_counts() const;

private:
    void iterate(); // 交替更新耦合属性、位移和试探应力，直到位移与应力同时收敛
    void accept_displacement(); // 同步收敛属性，再统一提交位移与求积点状态

    TrialField trial_displacement_; // 本次求解的独立试探位移，求解成功后才写回正式场
    PropertiesSystem& properties_;
    SolverSystem& solver_;
    OutputManager& output_manager_;
    MechanicsAssembly assembly_; // 汇总刚度与载荷，处理界面、指定位移和刚体约束
    MechanicsState mechanics_state_; // 试探与已接受的求积点总应变、应力
};

}
