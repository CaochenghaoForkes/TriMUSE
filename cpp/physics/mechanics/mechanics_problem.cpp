#include "physics/mechanics/mechanics_problem.hpp"

#include <chrono>

namespace trimuse
{

MechanicsProblem::MechanicsProblem(FemSystem& fem, RegionFieldData& accepted_displacement, PropertiesSystem& properties, SolverSystem& solver, OutputManager& output_manager, const MechanicsRegionConfigs& regions, const MechanicsBoundaryConfigs& boundaries, const MechanicsInterfaceConfigs& interfaces) // 初始化试探场、组装器及输出
    :
    trial_displacement_(fem, accepted_displacement),
    properties_(properties),
    solver_(solver),
    output_manager_(output_manager),
    assembly_(fem, trial_displacement_, regions, boundaries, interfaces),
    mechanics_state_(fem.domain_quadrature_point_count())
{
    assembly_.mark_coupled(properties_);
    properties_.require_field("stress", &mechanics_state_.trial_values().stress);
    const auto& state = mechanics_state_.trial_values();
    properties_.require_field("von_mises_stress", &state.von_mises_stress);
    properties_.require_field("max_principal_stress", &state.max_principal_stress);
}

void MechanicsProblem::solve()
{
    output_manager_.clear_solve_information("displacement");
    const auto started = std::chrono::steady_clock::now();
    const auto before = assembly_.counts();
    trial_displacement_.load(); // 正式位移 -> 试探位移，作为本次求解的初始猜测
    mechanics_state_.load(); // 已接受应力 -> 试探应力，作为本步属性更新的初始状态
    properties_.update_field_dependent_properties("displacement", true); // 同轮场采样由三类属性共用
    const auto current = assembly_.update(properties_.field_data()); // 更新系数，按缓存取得完整刚度与总载荷

    mfem::SparseMatrix system; // 约化并施加约束后的求解矩阵
    mfem::Vector system_load, solution; // 约束后系统的右端向量与独立自由度解
    assembly_.form_system(*current.matrix, *current.load, system, system_load, solution); // 将完整方程 matrix、load 约化并施加约束，得到 system、system_load 和初始解 solution
    solver_.solve_linear("displacement", system, system_load, solution, output_manager_);
    assembly_.recover(solution); // 通过约束映射 P 将独立自由度解恢复到完整试探场
    assembly_.update_state(mechanics_state_); // 用同一次组装的 C、beta 和新位移恢复试探总应变、应力
    trial_displacement_.accept();
    mechanics_state_.accept(); // 位移与求积点状态一起提交
    output_manager_.append_solve_information("displacement", "solve_elapsed_seconds", std::chrono::duration<double>(std::chrono::steady_clock::now() - started).count());
    for (const auto& [name, count] : assembly_.counts())
    {
        const auto old = before.find(name);
        output_manager_.append_solve_information("displacement", name + "_assemblies", count - (old == before.end() ? 0 : old->second));
    }
}

const MechanicsState::Values& MechanicsProblem::accepted_state() const
{
    return mechanics_state_.accepted_values();
}

const MechanicsAssembly::Counts& MechanicsProblem::assembly_counts() const
{
    return assembly_.counts();
}

}
