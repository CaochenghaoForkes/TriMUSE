# CRP-6 Case 5：350 μm 核芯的完整 TRISO 包覆层力学基准

对应 IAEA-TECDOC-CD-1674《Advances in High Temperature Gas Cooled Reactor Fuel Technology》第 9 章，输入见表 9.5–9.8，比较曲线见图 9.13。

在 Case 4d 的基础上，将核芯直径从 500 μm 改为 350 μm，增加 OPyC，并将内压由恒定值改为随注量线性增加，检查三层承载包覆结构中辐照尺寸变化、蠕变及变化内压的共同作用。

## 几何与载荷

| 区域 | 厚度或半径 / μm | 外半径 / μm | 是否参与力学求解 |
|---|---:|---:|---|
| kernel | 半径 175 | 175 | 否 |
| buffer | 厚度 100 | 275 | 否 |
| IPyC | 厚度 40 | 315 | 是 |
| SiC | 厚度 35 | 350 | 是 |
| OPyC | 厚度 40 | 390 | 是 |

- Buffer 与核芯、IPyC 断开；IPyC–SiC、SiC–OPyC 完美连接
- 指定内压作用在 IPyC 内表面，从 0 线性升至 15.54 MPa
- OPyC 外表面承受恒定外压 0.1 MPa
- 快中子注量从 0 增至 3 × 10²⁵ n/m²，能量阈值 E > 0.18 MeV
- 基准温度为 1273 K，按无热应力状态处理，不求解温度场
