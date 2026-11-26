# CRP-6 Case 7：高 BAF PyC 的 TRISO 包覆层力学基准

对应 IAEA-TECDOC-CD-1674《Advances in High Temperature Gas Cooled Reactor Fuel Technology》第 9 章，输入见表 9.5–9.8，比较曲线见图 9.15。

在 Case 6 的基础上，将 IPyC、OPyC 的初始 BAF 从 1.03 提高到 1.06，使用表 9.8 关联式（b）代替关联式（a）。几何、内压历史、弹性参数、蠕变系数、连接关系及数值设置均与当前 Case 6 相同。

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

## 文献曲线 CSV

`literature_curves.csv` 从原始 PDF 第 530 页（印刷页 516）图 9.15 的矢量线条提取，包含 IPyC 内表面切向应力 7 条、SiC 内表面切向应力 8 条，共 15 条机构曲线、2836 个点。提取点已回叠原图核对；数据属于文献图线数字化结果，不是各机构的原始计算输出。

列格式与 Case 5、6 相同：`case, quantity, institution, fluence_1e25_n_m2, stress_MPa, figure, pdf_page, method`。比较量为 `ipyc_tangential`、`sic_tangential`，注量为 Φ/(10²⁵ n/m²)，应力单位为 MPa，保留拉压符号。本图横轴的 10²⁵ n/m² 与基准表一致。

机构标识沿用前例。日本在 IPyC 图中仅有图例，未找到对应曲线，因此不填入该组数据；SiC 日本曲线仅保留原图实际存在的约 0.30–2.99 区间。其余曲线也不补齐未绘出的区间，初始点的小幅非零偏移保留为读图标定误差。

## 对比绘图

运行 `python CRP-6/case7/run.py --postprocess-only`，读取最近一次计算结果，生成 IPyC、SiC 内表面切向应力的二联文献对比图及汇总 CSV。TriMUSE 曲线取两个切向分量的界面平均值之平均，图例采用五列布局。输出位于对应的 `output/seed_*/case7_stress_history.png` 和 `.csv`。
