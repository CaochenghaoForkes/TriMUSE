#pragma once

#include <cstddef>

#include "common/state_value.hpp"

namespace trimuse
{

class FemSystem;
class MechanicsIntegrator;

class MechanicsState // 保存求积点上的力学状态，与 MechanicsAssembly::State 中的矩阵和载荷区分
{
public:
    struct Values // 下标为全域求积点编号，六分量顺序为 [11,22,33,23,13,12]，采用求解坐标系和张量剪应变
    {
        std::vector<VectorValue> strain; // 总应变 epsilon = B d，不扣除本征应变
        std::vector<VectorValue> stress; // 应力 sigma = C epsilon - beta，beta = C epsilon*
        std::vector<VectorValue> principal_strain; // 三个主总应变，按降序排列
        std::vector<VectorValue> principal_stress; // 三个主应力，按降序排列
        std::vector<double> von_mises_stress; // von Mises 等效应力，单位 Pa
        std::vector<double> max_principal_stress; // 第一主应力，即最大主应力，保留拉压符号，单位 Pa
        std::vector<double> radial_stress; // 材料局部厚度方向正应力，球形颗粒中为径向应力，单位 Pa
        std::vector<double> tangential_stress_1; // 材料第一切向正应力，保留拉压符号，单位 Pa
        std::vector<double> tangential_stress_2; // 材料第二切向正应力，保留拉压符号，单位 Pa
    };

    explicit MechanicsState(std::size_t point_count); // 按全域求积点总数准备试探与已接受状态的存储
    void update(const FemSystem& fem, const MechanicsIntegrator& integrator, const std::vector<ElasticityTensorValue>& elasticity, const std::vector<VectorValue>& eigenstrain_coefficients); // 调用积分器，根据试探位移和本构系数更新应力应变及各派生标量
    void load(); // 将已接受的应力应变及派生结果加载为试探状态
    void accept(); // 将试探应力应变及派生结果保存为已接受状态
    const Values& trial_values() const; // 读取试探应力应变及派生结果
    const Values& accepted_values() const; // 读取已接受的应力应变及派生结果

private:
    Values trial_values_; // 试探状态，包括应力应变、主值及局部正应力等标量
    Values accepted_values_; // 已接受状态，与试探状态保持相同结构
};

}
