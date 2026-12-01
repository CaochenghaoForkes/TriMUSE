# CRP-6 Case 10：HFR-K3/B/2 均值颗粒

依据 IAEA-TECDOC-CD-1674 第 9.3.1.2 节、表 9.12 和表 9.14。对应 PDF 第 532、533、535 页，印刷页 518、519、521；结果曲线为图 9.18，PDF 第 538 页。报告路径见同级 Case9 说明所引用的文献。

采用理想球体、二维轴对称及制造尺寸均值。与 Case9 使用同一套均匀恒温、气体释放与内压简化，只比较总气体压力和 SiC 切向应力，不计算统计失效份额。

## 报告参数

| 区域 | 半径或厚度 / μm | 外半径 / μm | 密度 / kg·m⁻³ | 参与力学 |
|---|---:|---:|---:|---|
| kernel | 半径 248.5 | 248.5 | 10810 | 否 |
| buffer | 厚度 94 | 342.5 | 1000 | 否 |
| IPyC | 厚度 41 | 383.5 | 1880 | 是 |
| SiC | 厚度 36 | 419.5 | 3200 | 是 |
| OPyC | 厚度 40 | 459.5 | 1880 | 是 |

- 核芯为 UO₂，O/U 原子比 2，U-235 占铀质量的 9.82%
- 辐照时间 359 EFPD，初始零燃耗，末态 10% FIMA
- 初始零快中子注量，末态 5.3×10²⁵ n/m²，E > 0.18 MeV
- 表 9.12 温度单位为 °C，取均匀恒温 1073°C，即 1346.15 K；恒温历史是本版对报告时间、体积平均温度的简化
- 外压 0.1 MPa

## 用组成定义核芯

`material.xml` 中直接填写完整核芯材料的初始核素质量份额。仅计 U235、U238、O16；将全部氧近似为 O16，忽略其他铀、氧同位素。9.82% 是铀内部的质量富集度，并非 U235 在整个 UO₂ 中的质量份额。

| 核素 | 占完整 UO₂ 材料的质量份额 |
|---|---:|
| U235 | 0.086554049770919697 |
| U238 | 0.79485175237693884 |
| O16 | 0.11859419785214154 |

换算采用 NIST 核素质量，与程序内置的重金属核素数据一致，氧取 M(O16)=15.99491461957 g/mol。令 e=0.0982：

$$
M_{\mathrm U}=\left(\frac{e}{M_{235}}+\frac{1-e}{M_{238}}\right)^{-1},\quad
w_{\mathrm U}=\frac{M_{\mathrm U}}{M_{\mathrm U}+2M_{\mathrm{O16}}}.
$$
$$
w_{235}=e\,w_{\mathrm U},\qquad w_{238}=(1-e)w_{\mathrm U},\qquad w_{\mathrm{O16}}=1-w_{\mathrm U}.
$$

材料卡使用以下无构造参数模型，不再手填平均摩尔质量和初始盘存常数：

```xml
<heavy_metal_molar_mass model="common.from_nuclide_symbols"/>
<initial_heavy_metal_inventory model="common.from_density_composition"/>
```

程序按初始积分权重求密度的体积积分，并由组成计算初始盘存；首次结果被接受后固定。理想球体的解析核对值为：

- 平均重金属摩尔质量：237.752112766 g/mol
- 初始核芯体积：6.4278804151e-11 m³
- 初始重金属盘存量：2.57599492206e-06 mol

数值计算采用实际曲边网格及求积结果，体积和盘存可能与解析球体有微小离散差异。与此前按自然氧平均摩尔质量估算的数值略有差别。

## 辐照输入与气体模型

报告规定 dFIMA/dt 恒定。平均体积裂变率取常数：

$$
\overline{f'''}=\rho_0\left(\sum_{i\in\mathrm{HM}}\frac{w_i}{M_i}\right)N_{\mathrm A}\frac{0.10}{359\times86400}
=7.78072248124\times10^{19}\ \mathrm{m^{-3}s^{-1}}.
$$

恒定快中子通量由末态注量除以辐照时间得到：

$$
\phi=\frac{5.3\times10^{25}}{359\times86400}
=1.70870731456\times10^{18}\ \mathrm{m^{-2}s^{-1}}.
$$

FIMA 用 `assembly.burnup_fima_fraction.common.accumulate_from_fission_rate` 累积。初始盘存与当前体积采用同一初始积分权重，密度及组成恒定，因此末态应达到 0.10。改变密度、组成或目标辐照历史后，需同步修改平均体积裂变率。

- 气体产生率：BISON 的 `kernel.bison_2021`
- 裂变气体扩散系数：`kernel.bison_2021`
- 裂变气体释放：逐域积分点 Booth，100 模态、等效晶粒半径 10 μm
- CO：逐域积分点 PANAMA OPF，停堆时刻为 359 天
- 内压：RK，气体源为 kernel，储气区域为 buffer
- Buffer 孔隙率：`buffer.default`，即 1−1000/2200≈0.54545；骨架密度 2200 kg/m³ 是本版自由体积近似
- 不计初始充气、核芯孔隙、脱粘间隙和变形体积修正

晶粒半径、模态数、骨架密度及 BISON/Booth/PANAMA/RK 组合均为本程序的模型选择，并非报告统一指定的气体子模型。

## 热与力学设置

热问题为无源稳态导热，初温和外表面温度均为 1073°C，各层导热率取 1 W/(m·K)，界面完美传热，以生成均匀温度场。不组装热膨胀。

核芯和 Buffer 不参与力学；kernel–buffer、buffer–IPyC 断开，IPyC–SiC、SiC–OPyC 完美接触。内部气压施加在 buffer–IPyC 界面的 IPyC 侧。

表 9.14 指定的 PyC 模型与 Case9 相同：蠕变系数 4.93×10⁻³⁵ m²/Pa，蠕变泊松比 0.4，辐照致应变采用关系式 (e)，程序模型名沿用 `pyc.crp6_case9`。PyC 的 E=39600 MPa、ν=0.33；SiC 的 E=370000 MPa、ν=0.13；剪切模量由各向同性关系计算。

报告列出的 IPyC/OPyC 初始 BAF 分别为 1.053/1.019。当前固定弹性和关系式 (e) 均不读取 BAF，因此未添加无效输入。密度分别按表值填写。

## 运行与输出

```bash
conda activate trimuse-dev
python CRP-6/case10/run.py
```

时间步和输出间隔均为 1 天；几何二阶、温度一阶、位移三阶，沿用 Case9 的求积与 Picard 设置。输出温度、径向与切向应力、界面两侧面积平均值，以及 FIMA、快中子注量、辐照时间、气体产生率、累计气体释放、内压、平均摩尔质量和初始盘存。

与图 9.18 比较时，横轴使用 %FIMA。SiC 应力保留内外表面的输出，报告未明确图线的径向取值位置。

## 文献曲线 CSV

`literature_curves.csv` 提取自报告 PDF 第 538 页（印刷页 524）图 9.18，包含总气体压力 9 条和 SiC 切向应力 7 条曲线，共 4029 个点。数据直接由 PDF 矢量线段取得，按图例颜色标注机构，并将提取点叠回原图核对。

列与 Case9 一致：`case,quantity,institution,burnup_percent_fima,value_MPa,figure,pdf_page,method`。`quantity` 为 `total_gas_pressure` 或 `sic_tangential_stress`；横轴为 %FIMA 数值（0～10，而非 0～0.10），压力和应力均为 MPa，保留应力拉压符号。纵坐标按原图标注的各个刻度标定。

压力曲线机构：USA/INL、USA/GA、Russian Federation、Republic of Korea、France、Japan、United Kingdom、Turkey、Germany。应力图只有前七个机构，未为 Turkey、Germany 补造曲线。

保留原图的起止区间和初始偏移，不对缺失段补点或外推。例如法国曲线截止约 9.925% FIMA，日本应力曲线从约 0.510% FIMA 开始。零附近约 0.003 MPa 的微小偏移来自原图坐标舍入；这些是文献图线数字化结果，不是各机构原始计算输出。报告没有明确 SiC 应力曲线的径向取值位置，因此数据名不标为内表面或层内最大应力。

## 对比绘图

`python CRP-6/case10/run.py --postprocess-only` 读取最近一次完整输出，生成 `case10_pressure_stress_history.png` 和同名 CSV。左图比较总气体压力，右图比较 SiC 切向应力，横轴为 %FIMA（0～10）。右图 TriMUSE 实线取 `ipyc_sic.sic` 内表面、点线取 `sic_opyc.sic` 外表面，两者均为两个切向分量面积平均值之平均。压力图采用同一实线图例。文献径向取值位置未明确，内外表面两条计算曲线用于展示位置差别，不据此宣称某一条与文献定义一致。
