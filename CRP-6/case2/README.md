# CRP-6 Case 2：单层 IPyC 球壳的弹性承压（BISO）

本算例对应 IAEA-TECDOC-CD-1674《Advances in High Temperature Gas Cooled Reactor Fuel Technology》第 9.2.1.2 节的 **Case 2 — simple BISO**。核芯直径为 500 μm，Buffer 厚 100 μm，唯一承载包覆层为厚 90 μm 的 IPyC；没有 SiC 和 OPyC。

目标是检验球壳压力载荷、弹性刚度、屏蔽区域自由度约化及应力恢复的实现。比较量为 **IPyC 内表面的最大切向拉应力**，解析参考值约为 **50.20 MPa**。本题不计算辐照损伤、蠕变、核芯肿胀、气体释放或失效概率。

## 1. 基准输入

| 参数 | 数值 |
|---|---:|
| 核芯直径 | 500 μm |
| 核芯外半径 | 250 μm |
| Buffer 厚度 | 100 μm |
| IPyC 内半径 a | 350 μm |
| IPyC 厚度 | 90 μm |
| IPyC 外半径 b | 440 μm |
| 核芯密度 | 10800 kg/m³ |
| Buffer 密度 | 950 kg/m³ |
| IPyC 密度 | 1900 kg/m³ |
| IPyC 杨氏模量 E | 39600 MPa |
| IPyC 泊松比 ν | 0.33 |
| IPyC 剪切模量 G | E / [2(1 + ν)] |
| IPyC 热膨胀系数 | 5.5 × 10⁻⁶ K⁻¹（本题热应力自由，不参与计算） |
| IPyC BAF | 1.0 |
| 内压 pᵢ | 25 MPa，恒定 |
| 外压 pₒ | 0.1 MPa，恒定 |
| 标称均匀温度 | 1273 K |
| 辐照时间、燃耗、快中子注量 | 均为 0 |

## 2. 解析解和对比量

取拉应力为正，半径 a ≤ r ≤ b：

$$
A=\frac{p_i a^3-p_o b^3}{b^3-a^3},\qquad
B=\frac{(p_i-p_o)a^3b^3}{b^3-a^3}.
$$

$$
\sigma_r(r)=A-\frac{B}{r^3},\qquad
\sigma_t(r)=A+\frac{B}{2r^3}.
$$

因此内、外表面的径向应力分别为 −25 MPa 和 −0.1 MPa，切向应力为：

$$
\sigma_t(a)=50.199659647\ \mathrm{MPa},\qquad
\sigma_t(b)=37.749659647\ \mathrm{MPa}.
$$

