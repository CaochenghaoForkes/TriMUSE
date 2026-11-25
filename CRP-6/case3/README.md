# CRP-6 Case 3：IPyC/SiC 双层球壳的弹性承压

本算例对应 IAEA-TECDOC-CD-1674《Advances in High Temperature Gas Cooled Reactor Fuel Technology》第 9.2.1.3 节的 **Case 3 — IPyC/SiC composite without fluence**。核芯直径为 500 μm，Buffer 厚 100 μm，IPyC 厚 40 μm，SiC 厚 35 μm；没有 OPyC。

目标是检验双层材料界面传力、弹性刚度、屏蔽区域自由度约化及两层应力恢复的实现。比较量为 **SiC 和 IPyC 内表面的最大切向拉应力**，文献参考值分别为 **104.4 MPa** 和 **8.8 MPa**；界面径向应力约为 **−18.8 MPa**。本题不计算辐照损伤、蠕变、肿胀、气体释放或失效概率。

## 1. 基准输入

| 参数 | 数值 |
|---|---:|
| 核芯直径 | 500 μm |
| 核芯外半径 | 250 μm |
| Buffer 厚度 | 100 μm |
| IPyC 内半径 | 350 μm |
| IPyC 厚度 | 40 μm |
| IPyC 外半径 | 390 μm |
| SiC 内半径 | 390 μm |
| SiC 厚度 | 35 μm |
| SiC 外半径 | 425 μm |
| 核芯密度 | 10800 kg/m³ |
| Buffer 密度 | 950 kg/m³ |
| IPyC 密度 | 1900 kg/m³ |
| SiC 密度 | 3200 kg/m³ |
| IPyC 杨氏模量 E | 39600 MPa |
| IPyC 泊松比 ν | 0.33 |
| IPyC 剪切模量 G | E / [2(1 + ν)] |
| SiC 杨氏模量 E | 370000 MPa |
| SiC 泊松比 ν | 0.13 |
| SiC 剪切模量 G | E / [2(1 + ν)] |
| IPyC 热膨胀系数 | 5.5 × 10⁻⁶ K⁻¹（本题热应力自由，不参与计算） |
| SiC 热膨胀系数 | 4.9 × 10⁻⁶ K⁻¹（本题热应力自由，不参与计算） |
| IPyC BAF | 1.03（零注量，不参与计算） |
| 内压 pᵢ | 25 MPa，恒定 |
| 外压 pₒ | 0.1 MPa，恒定 |
| 标称均匀温度 | 1273 K |
| 辐照时间、燃耗、快中子注量 | 均为 0 |

## 2. 解析解和对比量

界面压力 Π 由 IPyC 外表面与 SiC 内表面的径向位移连续确定，文献给出 Π ≈ 18.8 MPa。对每一层取拉应力为正，按 Lamé 解：

$$
A=\frac{p_i a^3-p_o b^3}{b^3-a^3},\qquad
B=\frac{(p_i-p_o)a^3b^3}{b^3-a^3},
$$

$$
\sigma_r(r)=A-\frac{B}{r^3},\qquad
\sigma_t(r)=A+\frac{B}{2r^3}.
$$

IPyC 层取 a = 350 μm、b = 390 μm、pᵢ = 25 MPa、pₒ = Π；SiC 层取 a = 390 μm、b = 425 μm、pᵢ = Π、pₒ = 0.1 MPa。代入后得到：

$$
\sigma_t^{\mathrm{SiC}}(390\ \mu\mathrm{m})\approx 104.4\ \mathrm{MPa},\qquad
\sigma_t^{\mathrm{IPyC}}(350\ \mu\mathrm{m})\approx 8.8\ \mathrm{MPa}.
$$

界面径向应力为 −18.8 MPa。两层 Lamé 精确解（Π = 18.757 MPa）给出 104.382 和 8.779 MPa，文献四舍五入为 104.4 和 8.8 MPa。


