#include "physics/mechanics/mechanics_problem.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <stdexcept>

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
    properties_.require_field("radial_stress", &state.radial_stress);
    properties_.require_field("tangential_stress_1", &state.tangential_stress_1);
    properties_.require_field("tangential_stress_2", &state.tangential_stress_2);
}

void MechanicsProblem::solve()
{
    output_manager_.clear_solve_information("displacement");
    const auto started = std::chrono::steady_clock::now();
    const auto before = assembly_.counts();
    trial_displacement_.load(); // 正式位移 -> 试探位移，作为本次求解的初始猜测
    mechanics_state_.load(); // 已接受应力 -> 试探应力，作为本步属性更新的初始状态
    iterate();
    output_manager_.append_solve_information("displacement", "solve_elapsed_seconds", std::chrono::duration<double>(std::chrono::steady_clock::now() - started).count());
    for (const auto& [name, count] : assembly_.counts())
    {
        const auto old = before.find(name);
        output_manager_.append_solve_information("displacement", name + "_assemblies", count - (old == before.end() ? 0 : old->second));
    }
}

void MechanicsProblem::iterate() // 在一个时间步内，反复更新蠕变等耦合属性、求解位移、恢复应力，直到位移和应力同时收敛
{
    const bool nonlinear = assembly_.coupled(properties_); // 询问组装器：当前启用的物理项，是否存在与位移求解相互反馈的属性
    const auto& picard = solver_.nonlinear_config("displacement"); // 取得位移场的 Picard 配置，包括相对容差、位移绝对容差、应力绝对容差和最大迭代次数
    for (int iteration = 0; iteration < (nonlinear ? picard.max_iterations : 1); ++iteration) // 如果存在耦合，最多执行 max_iterations 次；否则只求解一次
    {
        mfem::Vector iteration_delta = trial_displacement_.values(); // 保存本轮求解前的试探位移 u^j 后面会把这个向量改成相邻两轮的位移差
        const auto previous_stress = mechanics_state_.trial_values().stress; // 复制本轮开始时的试探应力 sigma^j 供后面比较
        properties_.update_field_dependent_properties("displacement", true); // 采样当前试探应力等力学结果，再更新与位移场耦合的属性
        const auto current = assembly_.update(properties_.field_data()); // 让各管理器读取更新后的属性，按变化标记刷新必要的区域缓存，并取得当前完整刚度矩阵和总载荷
        mfem::SparseMatrix system; // 准备施加约束后的求解矩阵、右端载荷和位移解向量
        mfem::Vector system_load, solution;
        assembly_.form_system(*current.matrix, *current.load, system, system_load, solution); // 把完整自由度方程转换为实际求解的系统，处理界面连接、指定位移和刚体约束
        solver_.solve_linear("displacement", system, system_load, solution, output_manager_); // 求解本轮线性方程，并记录线性求解信息
        assembly_.recover(solution); // 将约束后的独立自由度解恢复为完整位移，并写入试探位移场，得到 u^{j+1}
        assembly_.update_state(mechanics_state_); // 使用新位移，以及本轮组装采用的弹性矩阵和本征应变系数，恢复新的试探应变和应力
        const auto trial_values = trial_displacement_.values(); // 取出本轮求解后的完整试探位移 u^{j+1}
        iteration_delta -= trial_values; // delta 变成 u^j - u^{j+1}
        const double displacement_increment = iteration_delta.Normlinf(); // 位移变化的无穷范数
        double stress_increment = 0.0, stress_norm = 0.0; // 准备记录两轮应力的最大变化 和 本轮应力的最大绝对值，用于相对容差
        const auto& stress = mechanics_state_.trial_values().stress; // 取得本轮新试探应力数组的只读引用，不复制数组
        for (std::size_t point = 0; point < stress.size(); ++point) // 遍历积分点
        {
            for (int component = 0; component < 6; ++component) // 遍历 6 分量
            {
                stress_increment = std::max(stress_increment, std::abs(stress[point][component] - previous_stress[point][component])); // 不断更新相邻两轮应力的最大变化
                stress_norm = std::max(stress_norm, std::abs(stress[point][component])); // 不断更新本轮应力的最大绝对值
            }
        }
        const bool displacement_converged = displacement_increment <= picard.absolute_tolerance + picard.relative_tolerance * trial_values.Normlinf(); // 位移变化是否够小
        const bool stress_converged = stress_increment <= picard.stress_absolute_tolerance + picard.relative_tolerance * stress_norm; // 应力变化是否够小
        if (!nonlinear || (displacement_converged && stress_converged)) // 不耦合，或耦合但已收敛
        {
            accept_displacement(); // 先将耦合属性同步到最终试探应力，再把试探位移和积分点状态提交为正式状态
            output_manager_.append_solve_information("displacement", "picard_iterations", iteration + 1);
            output_manager_.append_solve_information("displacement", "final_displacement_increment_inf_norm_m", displacement_increment);
            output_manager_.append_solve_information("displacement", "final_stress_increment_inf_norm_Pa", stress_increment);
            return;
        }
    }
    throw std::runtime_error("力学 Picard 迭代未收敛");
}

void MechanicsProblem::accept_displacement()
{
    properties_.update_field_dependent_properties("displacement", true); // 将耦合属性同步至最终试探应力，属性历史快照由外层统一提交
    trial_displacement_.accept();
    mechanics_state_.accept();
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
