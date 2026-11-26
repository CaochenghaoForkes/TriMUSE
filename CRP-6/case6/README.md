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

## 材料模型

IPyC 与 OPyC 共用 `pyc` 材料：杨氏模量 39600 MPa，泊松比 0.33，蠕变泊松比 0.5。辐照致应变采用 `pyc.crp6d`，即表 9.8 关联式（a）的径向、切向注量积分；蠕变采用 `common.isotropy_from_constant_coefficient`，累计蠕变应变采用 `common.from_irradiation_creep_rate`。初始辐照致应变和蠕变应变均为零。

蠕变系数沿用当前 Case 4d 的 2.715 × 10⁻³⁵ m²/Pa；表 9.6 简写为 2.71 × 10⁻⁴ MPa⁻¹/(10²⁵ n/m²)。SiC 杨氏模量为 370000 MPa，泊松比为 0.13，仅采用弹性模型。

核芯和 Buffer 仅用于定义几何及储气区域，不参与承载。内压由基准直接给定，不计算裂变气体、CO 释放、核芯肿胀或发热。表 9.5 的标称辐照时间为 1000 EFPD、寿期末燃耗为 10% FIMA；本应力基准采用指定压力历史，无需计算燃耗。

## 数值推进与输出

沿用 Case 4d 的注量参数化：调度时间 0–3 s、等效通量 10²⁵ n/(m²·s)，对应注量 0–3 × 10²⁵ n/m²。内压通过 `common.time_series` 的两个端点 `(0 s, 0 MPa)`、`(3 s, 26.20 MPa)` 给定。调度时间不代表真实辐照时长。

二维轴对称、二阶几何、三阶 H1 位移场，域与面求积阶次均为 6；网格沿用当前 Case 5：包覆层目标尺寸为 2 μm，全局最小边长为 5 μm（实际尺寸受该下限限制）。时间步为 0.01 s，输出间隔为 0.1 s，含初始状态共 31 帧。

比较 IPyC、SiC 内表面切向应力随注量的变化，分别读取 `tangential_stress_1/2.interface_average.csv` 中的 `buffer_ipyc.ipyc` 和 `ipyc_sic.sic` 列。理想球对称时两切向分量相等，可取两者平均作为比较曲线。输出同时保留径向应力、各界面两侧平均应力、累计注量及指定内压。

在项目根目录运行：

```bash
python CRP-6/case6/run.py
```

结果保存到 `CRP-6/case6/output/seed_20261125/`；重复运行时输出管理器会创建新的结果目录。


`run.py` 在计算完成后生成 IPyC、SiC 内表面平均切向应力的二联文献对比图 `case6_stress_history.png`，并保存对应 CSV。TriMUSE 采用黑色实线，文献采用机构对应的彩色虚线及标记，图例为五列，保留拉压符号。仅重画已有结果可执行 `python CRP-6/case6/run.py --postprocess-only`。

## 文献曲线 CSV

`literature_curves.csv` 从图 9.14 的 PDF 矢量线条提取，来源为原始 PDF 第 529 页（印刷页 515），含 IPyC 内表面切向应力 7 条、SiC 内表面切向应力 8 条，共 15 条机构曲线、2659 个点。提取点已回叠原图核对；这些是文献曲线数字化数据，不是各机构原始计算输出。

列格式与 Case 5 相同：`case, quantity, institution, fluence_1e25_n_m2, stress_MPa, figure, pdf_page, method`。`quantity` 分别为 `ipyc_tangential`、`sic_tangential`，应力保留拉压符号。机构包括 USA/INL、USA/GA、Russian Federation、Republic of Korea、France、Japan、United Kingdom、Turkey；日本在 IPyC 图中仅有图例，未找到对应曲线，因此该组不填入日本数据。SiC 日本曲线仅保留原图实际存在的约 0.30–2.99 注量区间。

图中横轴标注 `*10^24 n/m^2`，与表 9.5 的终态注量 3 × 10²⁵ n/m² 不一致。沿用 Case 5 的处理：保留图中 0–3 的横坐标数值，按基准表使用 `fluence_1e25_n_m2`（Φ/(10²⁵ n/m²)）。初始应力点的小幅非零偏移保留为读图标定误差，不人为改成零。
