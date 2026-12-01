在之前用 TriMUSE 与 COMSOL 和一些简化解析解的对比中，已经对以下内容完成了验证
1. 稳态与瞬态导热
2. 稳态与瞬态核素扩散、放射性衰变
3. 界面热阻与跨界面传热
4. 场依赖物性引起的非线性响应
5. 体积力作用下的弹性变形
6. 热膨胀及材料间膨胀失配引起的热应力
7. 内外表面及内部界面承压
8. 非均匀、时变及混合边界条件下的物理响应
9. 热—力—核素输运的多场单向耦合

下面内容基于 CRP-6 基准题对 TriMUSE 的以下内容完成了验证：
1. 多层包覆颗粒的弹性响应与层间载荷传递
2. 各向异性辐照致收缩与膨胀
3. 应力相关的辐照蠕变及其温度依赖
4. 循环温度下热膨胀、辐照尺寸变化与蠕变的共同作用
5. 裂变气体产生及扩散释放
6. CO 产生与释放
7. 气体积累产生的内压及非理想气体效应
8. 气体内压驱动的包覆层应力演化
# CRP-6 基准题

CRP-6 是 IAEA 的 Coordinated Research Project No. 6，主题为 HTGR 燃料技术，2002 年启动、2009 年结束。组织了“燃料性能模型”和“裂变产物释放模型”两组基准题；最终报告为 IAEA-TECDOC-CD-1674《Advances in High Temperature Gas Cooled Reactor Fuel Technology》

本文档对 CRP-6 所含13个燃料性能 Case 进行介绍，并展示有限元多物理耦合程序 TriMUSE 的 CRP-6 基准验证结果

Cases1-8 为单颗粒假想参数验证，其中 Cases1-3 存在简化解析解
Cases9-13 代表真实实验中的颗粒群体

# Case1 -弹性 SiC

### 模型

![[Pasted image 20261201093841.png|500]]
  
### 参数

$$ \begin{array}{lll} \hline \text{参数} & \text{值} & \text{单位}\\ \hline \text{核芯外半径} & 250 & \mu\mathrm{m}\\ \text{Buffer 外半径} & 350 & \mu\mathrm{m}\\ \text{SiC 外半径} & 385 & \mu\mathrm{m}\\ \text{杨氏模量} & 370000 & \mathrm{MPa}\\ \text{泊松比} & 0.13 & -\\ \text{内压} & 25 & \mathrm{MPa}\\ \text{外压} & 0.1 & \mathrm{MPa}\\ \hline \end{array} $$

### 结果

该算例存在 SiC 层最大切向应力解析解
	![[CRP-6/附件/case1_stress_comparison.png|500]]


# Case2 -简单 BISO

### 模型

![[Pasted image 20261201100021.png|500]]

### 参数

$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 250 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 350 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 440 & \mu\mathrm{m}\\
\text{杨氏模量} & 39600 & \mathrm{MPa}\\
\text{泊松比} & 0.33 & -\\
\text{内压} & 25 & \mathrm{MPa}\\
\text{外压} & 0.1 & \mathrm{MPa}\\
\hline
\end{array}
$$

### 结果

该算例同样存在最大拉应力解析解
![[CRP-6/附件/case2_stress_comparison.png|500]]

# Case3 -无中子注量作用的 IPyC/SiC 复合层

### 模型

![[Pasted image 20261201100304.png|500]]

### 参数

$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 250 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 350 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 390 & \mu\mathrm{m}\\
\text{SiC 外半径} & 425 & \mu\mathrm{m}\\
\text{IPyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{IPyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{内压} & 25 & \mathrm{MPa}\\
\text{外压} & 0.1 & \mathrm{MPa}\\
\hline
\end{array}
$$

### 结果

该算例存在两层各自最大切向应力的解析解
![[CRP-6/附件/case3_stress_comparison.png|500]]

# Case4a~Case4d -有辐照效应的 IPyC/SiC 复合层

## Case4a -无蠕变、恒定肿胀的 IPyC/SiC 复合层

### 模型

![[Pasted image 20261201101405.png|500]]

### 参数

$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 250 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 350 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 390 & \mu\mathrm{m}\\
\text{SiC 外半径} & 425 & \mu\mathrm{m}\\
\text{IPyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{IPyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{内压} & 25 & \mathrm{MPa}\\
\text{外压} & 0.1 & \mathrm{MPa}\\
\text{快中子注量终值} & 3\times10^{25} & \mathrm{m^{-2}}\\
\text{IPyC 辐照线应变系数} & -5\times10^{-28} & \mathrm{m^{2}}\\
\hline
\end{array}
$$

### 结果

各界面处径向/切向应变，使用了 TriMUSE 后处理模块的域属性-界面属性映射功能，得到各个界面应力的均值供给对比
![[CRP-6/附件/case4a_stress_history.png|500]]

### 备注

该算例辐照致应变仅与快中子注量相关，该过程以及其他过程均与时间无关，所以将最终快中子注量平均到3秒内发生，程序输入对应的快中子注量率

该算例的各向同性辐照致应变采用常数线应变率 $s=\mathrm d\varepsilon^{\mathrm{irr}}/\mathrm d\Phi$，因此：
$$\varepsilon_r^{\mathrm{irr}}=\varepsilon_t^{\mathrm{irr}}=\varepsilon_0+s\Phi$$
后续算例的线应变率若随注量变化，则分别对径向、切向应变率积分，不能直接使用 $s(\Phi)\Phi$：
$$\varepsilon_d^{\mathrm{irr}}(\Phi)=\varepsilon_{d,0}^{\mathrm{irr}}+\int_0^\Phi s_d(\phi)\,\mathrm d\phi,\qquad d=r,t.$$

## Case4b -恒定蠕变、无肿胀的 IPyC/SiC 复合层

### 模型

![[Pasted image 20261201102818.png|500]]

### 参数

$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 250 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 350 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 390 & \mu\mathrm{m}\\
\text{SiC 外半径} & 425 & \mu\mathrm{m}\\
\text{IPyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{IPyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{内压} & 25 & \mathrm{MPa}\\
\text{外压} & 0.1 & \mathrm{MPa}\\
\text{快中子注量终值} & 3\times10^{25} & \mathrm{m^{-2}}\\
\text{IPyC 蠕变泊松比} & 0.5 & -\\
\text{IPyC 蠕变系数} & 2.715\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\
\hline
\end{array}
$$

### 结果

![[CRP-6/附件/case4b_stress_history.png|500]]

### 备注

该算例采样如下各向同性的辐照蠕变本构，其中 $K$ 就是指定的蠕变系数，之后的各个算例也是如此。注意，这里只是本构关系是各向同性，不意味着蠕变应变率各向同性
$$\dot{\boldsymbol\varepsilon}^{c}=K\dot\Phi\left[(1+\nu_c)\boldsymbol\sigma-\nu_c\operatorname{tr}(\boldsymbol\sigma)\mathbf I\right]$$

## Case4c -恒定蠕变与恒定肿胀的 IPyC/SiC 复合层

### 模型

![[Pasted image 20261201103336.png|500]]

### 参数

$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 250 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 350 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 390 & \mu\mathrm{m}\\
\text{SiC 外半径} & 425 & \mu\mathrm{m}\\
\text{IPyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{IPyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{内压} & 25 & \mathrm{MPa}\\
\text{外压} & 0.1 & \mathrm{MPa}\\
\text{快中子注量终值} & 3\times10^{25} & \mathrm{m^{-2}}\\
\text{IPyC 辐照线应变系数} & -5\times10^{-28} & \mathrm{m^{2}}\\
\text{IPyC 蠕变泊松比} & 0.5 & -\\
\text{IPyC 蠕变系数} & 2.715\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\
\hline
\end{array}
$$

### 结果

![[CRP-6/附件/case4c_stress_history.png|500]]

## Case4d -恒定蠕变与注量相关肿胀的 IPyC/SiC 复合层

### 模型

![[Pasted image 20261201104452.png|500]]

### 参数

$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 250 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 350 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 390 & \mu\mathrm{m}\\
\text{SiC 外半径} & 425 & \mu\mathrm{m}\\
\text{IPyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{IPyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{内压} & 25 & \mathrm{MPa}\\
\text{外压} & 0.1 & \mathrm{MPa}\\
\text{快中子注量终值} & 3\times10^{25} & \mathrm{m^{-2}}\\
\text{IPyC 辐照线应变系数} & \text{关系式 (a)} & -\\
\text{IPyC 蠕变泊松比} & 0.5 & -\\
\text{IPyC 蠕变系数} & 2.715\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\
\hline
\end{array}
$$

以下关系式统一使用归一化快中子注量：
$$x=\frac{\Phi}{10^{25}\ \mathrm{m^{-2}}}.$$

关系式 a，径向、切向线应变对归一化注量的变化率：
$$\frac{\mathrm d\varepsilon_d^{\mathrm{irr}}}{\mathrm dx}=p_d(x)=\sum_{i=0}^{3}A_{d,i}x^i,\qquad d=r,t.$$

$$
\begin{array}{lcccc}
\hline
 & A_0 & A_1 & A_2 & A_3\\
\hline
\text{径向} & -2.22642\times10^{-2} & 2.00861\times10^{-2} & -7.77024\times10^{-3} & 1.36334\times10^{-3}\\
\text{切向} & -1.91253\times10^{-2} & 2.63307\times10^{-3} & 1.69251\times10^{-3} & -3.53804\times10^{-4}\\
\hline
\end{array}
$$

### 结果

![[CRP-6/附件/case4d_stress_history.png|500]]

### 备注

CRP-6 给出的各个方向的线应变率实际上相当于：
$$\frac{\mathrm d\varepsilon_r^{\mathrm{irr}}}{\mathrm dx}=p_r(x), \qquad \frac{\mathrm d\varepsilon_t^{\mathrm{irr}}}{\mathrm dx}=p_t(x)$$
以关系式 (a) 为例，其三次多项式可写为：
$$p_d(x)=a_{d,0}+a_{d,1}x+a_{d,2}x^2+a_{d,3}x^3, \qquad d=r,t$$
因此，在一个时间步内，注量从 $x_k$ 增加至 $x_{k+1}$，因此应变增量为：
$$\Delta\varepsilon_d^{\mathrm{irr}} =\int_{x_k}^{x_{k+1}}p_d(x)\,\mathrm dx =\sum_{j=0}^{3} \frac{a_{d,j}}{j+1} \left(x_{k+1}^{j+1}-x_k^{j+1}\right)$$
程序对每步注量区间解析积分，再累加到上一时间步已接受的应变。关系式 (b)、(c)、(f) 也采用上述三次多项式积分；关系式 (e) 的径向多项式最高为五次，跨过 $x=6.08$ 时分别积分多项式段与恒定速率段。不同关系式通过所给系数体现相应的辐照尺寸变化规律。
# Case5 -TRISO，350 微米核芯

### 模型

![[Pasted image 20261201111311.png|500]]

### 参数

$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 175 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 275 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 315 & \mu\mathrm{m}\\
\text{SiC 外半径} & 350 & \mu\mathrm{m}\\
\text{OPyC 外半径} & 390 & \mu\mathrm{m}\\
\text{PyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{PyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{内压（线性升至）} & 15.54 & \mathrm{MPa}\\
\text{外压} & 0.1 & \mathrm{MPa}\\
\text{快中子注量终值} & 3\times10^{25} & \mathrm{m^{-2}}\\
\text{PyC 辐照线应变系数} & \text{关系式 (a)} & -\\
\text{PyC 蠕变泊松比} & 0.5 & -\\
\text{PyC 蠕变系数} & 2.715\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\
\hline
\end{array}
$$

### 结果

![[CRP-6/附件/case5_stress_history.png|500]]

# Case6 -TRISO，500 微米核芯

### 模型

![[Pasted image 20261201111853.png|500]]

### 参数

$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 250 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 350 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 390 & \mu\mathrm{m}\\
\text{SiC 外半径} & 425 & \mu\mathrm{m}\\
\text{OPyC 外半径} & 465 & \mu\mathrm{m}\\
\text{PyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{PyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{内压（线性升至）} & 26.20 & \mathrm{MPa}\\
\text{外压} & 0.1 & \mathrm{MPa}\\
\text{快中子注量终值} & 3\times10^{25} & \mathrm{m^{-2}}\\
\text{PyC 辐照线应变系数} & \text{关系式 (a)} & -\\
\text{PyC 蠕变泊松比} & 0.5 & -\\
\text{PyC 蠕变系数} & 2.715\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\
\hline
\end{array}
$$

### 结果

![[CRP-6/附件/case6_stress_history.png|500]]

# Case7 -TRISO，高 BAF

### 模型

![[Pasted image 20261201112134.png|500]]

### 参数

$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 250 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 350 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 390 & \mu\mathrm{m}\\
\text{SiC 外半径} & 425 & \mu\mathrm{m}\\
\text{OPyC 外半径} & 465 & \mu\mathrm{m}\\
\text{PyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{PyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{内压（线性升至）} & 26.20 & \mathrm{MPa}\\
\text{外压} & 0.1 & \mathrm{MPa}\\
\text{快中子注量终值} & 3\times10^{25} & \mathrm{m^{-2}}\\
\text{PyC 辐照线应变系数} & \text{关系式 (b)} & -\\
\text{PyC 蠕变泊松比} & 0.5 & -\\
\text{PyC 蠕变系数} & 2.715\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\
\hline
\end{array}
$$
关系式 b，径向、切向线应变对归一化注量的变化率：
$$\frac{\mathrm d\varepsilon_d^{\mathrm{irr}}}{\mathrm dx}=p_d(x)=\sum_{i=0}^{3}A_{d,i}x^i,\qquad d=r,t.$$
$$ \begin{array}{lcccc} \hline & A_0 & A_1 & A_2 & A_3\\ \hline \text{径向} & -2.12522\times10^{-2} & 1.83715\times10^{-2} & -5.05553\times10^{-3} & 7.27026\times10^{-4}\\ \text{切向} & -1.79113\times10^{-2} & -3.42182\times10^{-3} & 5.03465\times10^{-3} & -8.88086\times10^{-4}\\ \hline \end{array} $$
### 结果

![[CRP-6/附件/case7_stress_history.png|500]]

# Case8 -TRISO，循环温度历史

### 模型

![[Pasted image 20261201113509.png|500]]

### 参数

$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 250 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 350 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 390 & \mu\mathrm{m}\\
\text{SiC 外半径} & 425 & \mu\mathrm{m}\\
\text{OPyC 外半径} & 465 & \mu\mathrm{m}\\
\text{PyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{PyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{PyC 热膨胀系数} & 5.35\times10^{-6} & \mathrm{K^{-1}}\\
\text{SiC 热膨胀系数} & 4.90\times10^{-6} & \mathrm{K^{-1}}\\
\text{外压} & 0.1 & \mathrm{MPa}\\
\text{内压} & 0\sim26.13\ (\text{见表}) & \mathrm{MPa}\\
\text{均匀温度} & 循环 (\text{见表}) & \mathrm{K}\\
\text{快中子注量终值} & 3\times10^{25} & \mathrm{m^{-2}}\\
\text{PyC 辐照线应变系数} & \text{关系式 (c)} & -\\
\text{PyC 蠕变泊松比} & 0.5 & -\\
\text{PyC 蠕变系数} & \text{关系式 (d)} & -\\
\hline
\end{array}
$$
$$
\begin{array}{ccc}
\hline
x & p_{\mathrm{i}}/\mathrm{MPa} & T/\mathrm{K}\\
\hline
0.00 & 0    & 873\\
0.29 & 0.14 & 1273\\
0.30 & 0.02 & 873\\
0.59 & 0.94 & 1273\\
0.60 & 0.04 & 873\\
0.89 & 2.59 & 1273\\
0.90 & 0.07 & 873\\
1.19 & 4.87 & 1273\\
1.20 & 0.10 & 873\\
1.49 & 7.64 & 1273\\
1.50 & 0.14 & 873\\
1.79 & 10.79 & 1273\\
1.80 & 0.20 & 873\\
2.09 & 14.26 & 1273\\
2.10 & 0.26 & 873\\
2.39 & 17.99 & 1273\\
2.40 & 0.33 & 873\\
2.69 & 21.96 & 1273\\
2.70 & 0.41 & 873\\
2.99 & 26.13 & 1273\\
3.00 & 0.50 & 873\\
\hline
\end{array}
$$
关系式 c，径向、切向线应变对归一化注量的变化率：
$$\frac{\mathrm d\varepsilon_d^{\mathrm{irr}}}{\mathrm dx}=p_d(x)=\sum_{i=0}^{3}A_{d,i}x^i,\qquad d=r,t.$$
$$
\begin{array}{lcccc}
\hline
 & A_0 & A_1 & A_2 & A_3\\
\hline
\text{径向} & -1.80613\times10^{-2} & 9.82884\times10^{-3} & -2.25937\times10^{-3} & 4.03266\times10^{-4}\\
\text{切向} & -1.78392\times10^{-2} & 1.71315\times10^{-3} & 2.32979\times10^{-3} & -4.91648\times10^{-4}\\
\hline
\end{array}
$$
关系式 d，温度相关蠕变系数：
$$K(T_C)=\left(4.386\times10^{-4}-9.70\times10^{-7}T_C+8.0294\times10^{-10}T_C^2\right)\times10^{-31}\ \mathrm{m^2\,Pa^{-1}}.$$
其中 $T_C$ 为摄氏温度数值，$T_C=T_K-273.15$；前述循环温度表使用 K，代入本式前需转换为摄氏温度。括号内多项式对应原报告的 $\mathrm{MPa^{-1}}/(10^{25}\ \mathrm{n/m^2})$，乘 $10^{-31}$ 转为程序使用的 $\mathrm{m^2\,Pa^{-1}}$。

Case8 的热膨胀无应力参考温度为 $T_{\mathrm{ref}}=873\ \mathrm K$，与输入卡一致；各层热应变按 $\varepsilon_{\mathrm{th}}=\alpha(T-T_{\mathrm{ref}})$ 计算。
### 结果

![[CRP-6/附件/case8_stress_history.png|500]]


# Case9 -HRB22 试验

### 模型

![[Pasted image 20261201135953.png|500]]

### 参数

材料属性
  
$$ \begin{array}{lll} \hline \text{参数} & \text{值} & \text{单位}\\ \hline \text{核芯外半径} & 272 & \mu\mathrm{m}\\ \text{Buffer 外半径} & 369 & \mu\mathrm{m}\\ \text{IPyC 外半径} & 402 & \mu\mathrm{m}\\ \text{SiC 外半径} & 436 & \mu\mathrm{m}\\ \text{OPyC 外半径} & 475 & \mu\mathrm{m}\\ \text{O/U 原子比} & 2 & -\\ \text{C/U 原子比} & 0 & -\\ \text{U-235 富集度} & 4.07 & \mathrm{wt\%}\\ \text{核芯密度} & 10840 & \mathrm{kg\,m^{-3}}\\ \text{PyC 杨氏模量} & 39600 & \mathrm{MPa}\\ \text{PyC 泊松比} & 0.33 & -\\ \text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\ \text{SiC 泊松比} & 0.13 & -\\ \text{PyC 蠕变泊松比} & 0.4 & -\\ \text{PyC 蠕变系数} & 4.93\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\ \text{PyC 辐照线应变系数} & \text{关系式 (e)} & -\\ \hline \end{array} $$
辐照历史
$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{辐照时间} & 89 & \mathrm{efpd}\\
\text{寿期末燃耗} & 4.79 & \%\,\mathrm{FIMA}\\
\text{快中子注量终值} & 2.1\times10^{25} & \mathrm{m^{-2}}\\
\text{时间平均、体积平均温度} & 1303 & {}^{\circ}\mathrm{C}\\
\text{环境压力} & 0.1 & \mathrm{MPa}\\
\text{Buffer 孔隙率} & 0.5 & -\\
\hline
\end{array}
$$

关系式 e，径向、切向线应变对归一化注量的变化率：
$$\frac{\mathrm d\varepsilon_d^{\mathrm{irr}}}{\mathrm dx}=p_d(x)=\begin{cases}\displaystyle\sum_{i=0}^{5}A_{d,i}x^i,&x\leq6.08,\\ c_d,&x>6.08,\end{cases}\qquad d=r,t.$$
切向多项式的 $A_4=A_5=0$；恒定段系数为 $c_r=0.0954$、$c_t=-0.0249$。
多项式段（x<6.08）：
$$
\begin{array}{lcccccc}
\hline
 & A_0 & A_1 & A_2 & A_3 & A_4 & A_5\\
\hline
\text{径向} & -1.43234\times10^{-1} & 2.62692\times10^{-1} & -1.74247\times10^{-1} & 5.67549\times10^{-2} & -8.36313\times10^{-3} & 4.52013\times10^{-4}\\
\text{切向} & -3.24737\times10^{-2} & 9.07826\times10^{-3} & -2.10029\times10^{-3} & 1.30457\times10^{-4} & 0 & 0\\
\hline
\end{array}
$$
恒定段（x>6.08）
$$
\begin{array}{lcc}
\hline
 & \text{径向} & \text{切向}\\
\hline
\text{线应变率} & 0.0954 & -0.0249\\
\hline
\end{array}
$$


### 结果

![[case9_pressure_stress_history 1.png|500]]

### 备注

孔隙率0.5是按照密度与体积推得的，我们假设无空隙的碳的密度为 2200 kg/m3，则按照报告中的 buffer 密度 1100 kg/m3，推出（以下算例同样）
报告未明确无应力参考温度。本计算假设颗粒在给定均匀辐照温度下初始无热应力，后续保持恒温，不模拟此前升温过程，因此不计热膨胀应力（以下算例同样）

# Case10 -HFR-K3 试验，球 B/2

### 模型

![[Pasted image 20261201140928.png|500]]

### 参数

材料属性
$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 248.5 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 342.5 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 383.5 & \mu\mathrm{m}\\
\text{SiC 外半径} & 419.5 & \mu\mathrm{m}\\
\text{OPyC 外半径} & 459.5 & \mu\mathrm{m}\\
\text{O/U 原子比} & 2 & -\\
\text{C/U 原子比} & 0 & -\\
\text{U-235 富集度} & 9.82 & \mathrm{wt\%}\\
\text{核芯密度} & 10810 & \mathrm{kg\,m^{-3}}\\
\text{PyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{PyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{PyC 蠕变泊松比} & 0.4 & -\\
\text{PyC 蠕变系数} & 4.93\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\
\text{PyC 辐照线应变系数} & \text{关系式 (e)} & -\\
\hline
\end{array}
$$
辐照历史
$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{辐照时间} & 359 & \mathrm{efpd}\\
\text{寿期末燃耗} & 10 & \%\,\mathrm{FIMA}\\
\text{快中子注量终值} & 5.3\times10^{25} & \mathrm{m^{-2}}\\
\text{时间平均、体积平均温度} & 1073 & {}^{\circ}\mathrm{C}\\
\text{环境压力} & 0.1 & \mathrm{MPa}\\
\text{Buffer 孔隙率} & 0.5455 & -\\
\hline
\end{array}
$$

### 结果

![[CRP-6/附件/case10_pressure_stress_history.png|500]]

# Case11 -HFR-P4 试验，燃料元件 3

### 模型

![[Pasted image 20261201141415.png|500]]

### 参数

材料属性
$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 248.5 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 342.5 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 383.5 & \mu\mathrm{m}\\
\text{SiC 外半径} & 419.5 & \mu\mathrm{m}\\
\text{OPyC 外半径} & 459.5 & \mu\mathrm{m}\\
\text{O/U 原子比} & 2 & -\\
\text{C/U 原子比} & 0 & -\\
\text{U-235 富集度} & 9.82 & \mathrm{wt\%}\\
\text{核芯密度} & 10810 & \mathrm{kg\,m^{-3}}\\
\text{PyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{PyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{PyC 蠕变泊松比} & 0.4 & -\\
\text{PyC 蠕变系数} & 4.93\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\
\text{PyC 辐照线应变系数} & \text{关系式 (e)} & -\\
\hline
\end{array}
$$
辐照历史
$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{辐照时间} & 351 & \mathrm{efpd}\\
\text{寿期末燃耗} & 14 & \%\,\mathrm{FIMA}\\
\text{快中子注量终值} & 7.2\times10^{25} & \mathrm{m^{-2}}\\
\text{时间平均、体积平均温度} & 1335 & {}^{\circ}\mathrm{C}\\
\text{环境压力} & 0.1 & \mathrm{MPa}\\
\text{Buffer 孔隙率} & 0.5455 & -\\
\hline
\end{array}
$$
### 结果

![[CRP-6/附件/case11_pressure_stress_history.png|500]]

# Case12 -NPR-1 试验，A5 芯块

### 模型

![[Pasted image 20261201141947.png|500]]

### 参数

材料属性
$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 100 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 202 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 255 & \mu\mathrm{m}\\
\text{SiC 外半径} & 290 & \mu\mathrm{m}\\
\text{OPyC 外半径} & 329 & \mu\mathrm{m}\\
\text{O/U 原子比} & 1.51 & -\\
\text{C/U 原子比} & 0.36 & -\\
\text{U-235 富集度} & 93.15 & \mathrm{wt\%}\\
\text{核芯密度} & 10520 & \mathrm{kg\,m^{-3}}\\
\text{PyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{PyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{PyC 蠕变泊松比} & 0.5 & -\\
\text{PyC 蠕变系数} & 2.70\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\
\text{PyC 辐照线应变系数} & \text{关系式 (f)} & -\\
\hline
\end{array}
$$
辐照历史
$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{辐照时间} & 170 & \mathrm{efpd}\\
\text{寿期末燃耗} & 79 & \%\,\mathrm{FIMA}\\
\text{快中子注量终值} & 3.8\times10^{25} & \mathrm{m^{-2}}\\
\text{时间平均、体积平均温度} & 1260 & {}^{\circ}\mathrm{C}\\
\text{环境压力} & 0.1 & \mathrm{MPa}\\
\text{Buffer 孔隙率} & 0.5636 & -\\
\hline
\end{array}
$$
关系式 f，径向、切向线应变对归一化注量的变化率：
$$\frac{\mathrm d\varepsilon_d^{\mathrm{irr}}}{\mathrm dx}=p_d(x)=\sum_{i=0}^{3}A_{d,i}x^i,\qquad d=r,t.$$
$$
\begin{array}{lcccc}
\hline
 & A_0 & A_1 & A_2 & A_3\\
\hline
\text{径向} & -2.13483\times10^{-2} & 1.64999\times10^{-2} & -3.80252\times10^{-3} & 4.73765\times10^{-4}\\
\text{切向} & -1.83549\times10^{-2} & -3.29740\times10^{-3} & 5.47396\times10^{-3} & -1.03249\times10^{-3}\\
\hline
\end{array}
$$

### 结果

![[CRP-6/附件/case12_pressure_stress_history.png|500]]

### 备注

本算例是 UCO 核芯，理论来说 CO 的产生与释放很少，因此 Case12 中 TriMUSE 关闭了 CO 模型

# Case13 -HFR-EU1 试验

### 模型

![[Pasted image 20261201151724.png|500]]

### 参数

材料属性
$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{核芯外半径} & 251 & \mu\mathrm{m}\\
\text{Buffer 外半径} & 346 & \mu\mathrm{m}\\
\text{IPyC 外半径} & 387 & \mu\mathrm{m}\\
\text{SiC 外半径} & 422 & \mu\mathrm{m}\\
\text{OPyC 外半径} & 462 & \mu\mathrm{m}\\
\text{O/U 原子比} & 2 & -\\
\text{C/U 原子比} & 0 & -\\
\text{U-235 富集度} & 16.7 & \mathrm{wt\%}\\
\text{核芯密度} & 10810 & \mathrm{kg\,m^{-3}}\\
\text{PyC 杨氏模量} & 39600 & \mathrm{MPa}\\
\text{PyC 泊松比} & 0.33 & -\\
\text{SiC 杨氏模量} & 370000 & \mathrm{MPa}\\
\text{SiC 泊松比} & 0.13 & -\\
\text{PyC 蠕变泊松比} & 0.4 & -\\
\text{PyC 蠕变系数} & 4.93\times10^{-35} & \mathrm{m^{2}\,Pa^{-1}}\\
\text{PyC 辐照线应变系数} & \text{关系式 (e)} & -\\
\hline
\end{array}
$$
辐照历史
$$
\begin{array}{lll}
\hline
\text{参数} & \text{值} & \text{单位}\\
\hline
\text{辐照时间} & 600 & \mathrm{efpd}\\
\text{寿期末燃耗} & 20 & \%\,\mathrm{FIMA}\\
\text{快中子注量终值} & 5.4\times10^{25} & \mathrm{m^{-2}}\\
\text{时间平均、体积平均温度} & 1298 & \mathrm{K}\\
\text{环境压力} & 0.1 & \mathrm{MPa}\\
\text{Buffer 孔隙率} & 0.5409 & -\\
\hline
\end{array}
$$
### 结果

![[case13_pressure_stress_history 1.png|500]]