# CRP-6 Case 6：500 μm 核芯的完整 TRISO 包覆层力学基准

对应 IAEA-TECDOC-CD-1674《Advances in High Temperature Gas Cooled Reactor Fuel Technology》第 9 章，输入见表 9.5–9.8，比较曲线见图 9.14。

在 Case 5 的基础上，将核芯直径从 350 μm 改为 500 μm，指定内压终值从 15.54 MPa 改为 26.20 MPa。包覆层厚度、材料模型、辐照历史、连接关系及求解配置均沿用当前 Case 5。

## 几何与载荷

| 区域 | 厚度或半径 / μm | 外半径 / μm | 是否参与力学求解 |
|---|---:|---:|---|
| kernel | 半径 250 | 250 | 否 |
| buffer | 厚度 100 | 350 | 否 |
| IPyC | 厚度 40 | 390 | 是 |
| SiC | 厚度 35 | 425 | 是 |
| OPyC | 厚度 40 | 465 | 是 |

- Buffer 与核芯、IPyC 断开；IPyC–SiC、SiC–OPyC 完美连接
- 指定内压作用在 IPyC 内表面，从 0 线性升至 26.20 MPa
- OPyC 外表面承受恒定外压 0.1 MPa
- 快中子注量从 0 增至 3 × 10²⁵ n/m²，能量阈值 E > 0.18 MeV
- 基准温度为 1273 K，按无热应力状态处理，不求解温度场
