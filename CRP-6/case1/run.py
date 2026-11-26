from pathlib import Path
import csv
import sys

project_directory = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(project_directory))
from trimuse.main import main
from trimuse.postprocess.plot_style import plot_style

@plot_style
def examine(output_directory: str | Path = Path(__file__).with_name("output") / "seed_20261125") -> Path:
    """比较最后一帧 SiC 积分点峰值与球壳内表面切向应力解析解"""
    from matplotlib.figure import Figure
    from matplotlib.backends.backend_agg import FigureCanvasAgg

    output_directory = Path(output_directory)
    tangential_maxima = []
    for name in ("tangential_stress_1", "tangential_stress_2"):
        csv_path = output_directory / "scalar_properties" / f"{name}.region_maximum.csv"
        with csv_path.open(encoding="utf-8", newline="") as stream:
            rows = list(csv.DictReader(stream))
        tangential_maxima.append(float(rows[-1]["sic"]))
    numerical = max(tangential_maxima) # 球对称时两个切向应力相等，离散后取两者较大的峰值

    inner_radius, outer_radius = 350e-6, 385e-6 # m，Case 1 球壳内外半径
    inner_pressure, outer_pressure = 25e6, 0.1e6 # Pa，Case 1 规定的内外压力
    a3, b3 = inner_radius ** 3, outer_radius ** 3
    analytical = (inner_pressure * (2.0 * a3 + b3) - 3.0 * outer_pressure * b3) / (2.0 * (b3 - a3))
    difference = numerical - analytical
    relative_difference = difference / analytical * 100.0
    print(f"解析解：{analytical / 1e6:.9f} MPa")
    print(f"TriMUSE：{numerical / 1e6:.9f} MPa（cycle={rows[-1]['cycle']}，t={rows[-1]['time']} s）")
    print(f"差值（TriMUSE − 解析解）：{difference:.6f} Pa = {difference / 1e6:.9f} MPa")
    print(f"相对差值：{relative_difference:+.6f}%")

    countries = ["France", "Japan", "Republic of Korea", "Russian Federation", "Turkey", "United Kingdom", "USA/GA", "USA/INL", "TriMUSE"]
    values = [125.4, 125.79, 125.19, 125.2, 125.2, 125.1, 125.9, 125.2, numerical / 1e6] # 文献表 9.9，单位 MPa
    positions = [0.4 * index for index in range(len(countries))]
    figure = Figure(figsize=(10.0, 6.0))
    FigureCanvasAgg(figure)
    axes = figure.subplots()
    bars = axes.bar(positions, values, width=0.2, color=["#3C5488"] * 8 + ["#E64B35"], edgecolor="black", linewidth=1.0, zorder=3)
    labels = [f"{value:g}" for value in values[:-1]] + [f"{values[-1]:.6f}"]
    axes.bar_label(bars, labels=labels, padding=6, fontsize=12)
    axes.axhline(analytical / 1e6, color="#333333", linestyle="--", linewidth=1.5, label=f"Analytical: {analytical / 1e6:.6f} MPa", zorder=4)
    axes.set_title(f"TriMUSE relative error: {abs(relative_difference):.6f}%", pad=14)
    axes.set_ylabel("Maximum SiC tangential stress (MPa)")
    axes.set_ylim(0.0, max(values) * 1.16)
    axes.tick_params(axis="x", labelsize=12, length=0, pad=9)
    axes.set_xticks(positions, countries, rotation=30, ha="right", rotation_mode="anchor")
    # axes.grid(axis="y", alpha=0.2, zorder=0)
    axes.spines[["top", "right"]].set_visible(False)
    axes.legend(loc="upper right", fontsize=12)
    figure.tight_layout()
    figure_path = output_directory / "case1_stress_comparison.png"
    figure.savefig(figure_path)
    print(f"柱形对比图：{figure_path}")
    return figure_path


if __name__ == "__main__":
    output_directory = main(Path(__file__).with_name("case.xml"))
    examine(output_directory)
