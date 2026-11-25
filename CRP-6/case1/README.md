# CRP-6 Case 1：单层 SiC 球壳的弹性承压

本算例对应 IAEA-TECDOC-CD-1674《Advances in High Temperature Gas Cooled Reactor Fuel Technology》第 9.2.1.1 节的 **Case 1 — elastic SiC**。核芯直径为 500 μm，Buffer 厚 100 μm，唯一承载包覆层为厚 35 μm 的 SiC；没有 IPyC 和 OPyC。

目标是检验球壳压力载荷、弹性刚度、屏蔽区域自由度约化及应力恢复的实现。比较量为 **SiC 内表面的最大切向拉应力**，解析参考值约为 **125.19 MPa**。本题不计算辐照损伤、蠕变、核芯肿胀、气体释放或失效概率。

## 1. 基准输入

| 参数 | 数值 |
|---|---:|
| 核芯直径 | 500 μm |
| 核芯外半径 | 250 μm |
| Buffer 厚度 | 100 μm |
| SiC 内半径 a | 350 μm |
| SiC 厚度 | 35 μm |
| SiC 外半径 b | 385 μm |
| 核芯密度 | 10800 kg/m³ |
| Buffer 密度 | 950 kg/m³ |
| SiC 密度 | 3200 kg/m³ |
| SiC 杨氏模量 E | 370000 MPa |
| SiC 泊松比 ν | 0.13 |
| SiC 剪切模量 G | E / [2(1 + ν)] |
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
\sigma_t(a)=125.189879154\ \mathrm{MPa},\qquad
\sigma_t(b)=112.739879154\ \mathrm{MPa}.
$$

## 局部应力输出

模拟卡直接输出 `radial_stress`、`tangential_stress_1`、`tangential_stress_2`，并分别计算 `region_maximum`、`region_minimum`。三者均为材料局部正应力，单位 Pa，拉应力为正。理想球形颗粒的局部厚度方向即径向，另外两项为两个切向分量。

`run.py` 的 `examine()` 从两个切向应力的 `region_maximum.csv` 读取最后一帧 `sic` 列，取较大者与内表面解析值比较。径向应力的区域最小值、最大值分别应随网格加密趋近 −25 MPa、−0.1 MPa。屏蔽区域输出为零占位，比较时只读取 `sic` 列。
