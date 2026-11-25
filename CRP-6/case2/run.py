from pathlib import Path
import csv
import sys

project_directory = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(project_directory))
from trimuse.main import main
from trimuse.postprocess.plot_style import plot_style

@plot_style
def examine(output_directory: str | Path = Path(__file__).with_name("output") / "seed_20261125") -> Path:
    """比较最后一帧 IPyC 积分点峰值与球壳内表面切向应力解析解"""
    from matplotlib.figure import Figure
    from matplotlib.backends.backend_agg import FigureCanvasAgg

    output_directory = Path(output_directory)
    tangential_maxima = []
    for name in ("tangential_stress_1", "tangential_stress_2"):
        csv_path = output_directory / "scalar_properties" / f"{name}.region_maximum.csv"
        with csv_path.open(encoding="utf-8", newline="") as stream:
            rows = list(csv.DictReader(stream))
        tangential_maxima.append(float(rows[-1]["ipyc"]))
    numerical = max(tangential_maxima) # 球对称时两个切向应力相等，离散后取两者较大的峰值

    inner_radius, outer_radius = 350e-6, 440e-6 # m，Case 2 球壳内外半径
    inner_pressure, outer_pressure = 25e6, 0.1e6 # Pa，Case 2 规定的内外压力
    a3, b3 = inner_radius ** 3, outer_radius ** 3
    analytical = (inner_pressure * (2.0 * a3 + b3) - 3.0 * outer_pressure * b3) / (2.0 * (b3 - a3))
    difference = numerical - analytical
    relative_difference = difference / analytical * 100.0
    print(f"解析解：{analytical / 1e6:.9f} MPa")
    print(f"TriMUSE：{numerical / 1e6:.9f} MPa（cycle={rows[-1]['cycle']}，t={rows[-1]['time']} s）")
    print(f"差值（TriMUSE − 解析解）：{difference:.6f} Pa = {difference / 1e6:.9f} MPa")
    print(f"相对差值：{relative_difference:+.6f}%")

    figure = Figure(figsize=(6.4, 5.0))
    FigureCanvasAgg(figure)
    axes = figure.subplots()
    values = [analytical / 1e6, numerical / 1e6]
    bars = axes.bar(["Analytical", "TriMUSE"], values, width=0.55, color=["#3C5488", "#E64B35"], zorder=3)
    axes.bar_label(bars, labels=[f"{value:.6f}" for value in values], padding=6, fontsize=13)
    axes.set_title("CRP-6 Case 2", pad=14)
    axes.set_ylabel("Maximum tangential stress (MPa)")
    axes.set_ylim(0.0, max(values) * 1.2)
    axes.grid(axis="y", alpha=0.2, zorder=0)
    axes.spines[["top", "right"]].set_visible(False)
    axes.text(0.5, 0.96, f"Relative difference: {relative_difference:+.6f}%", transform=axes.transAxes, ha="center", va="top", fontsize=12)
    figure.tight_layout()
    figure_path = output_directory / "case2_stress_comparison.png"
    figure.savefig(figure_path)
    print(f"柱形对比图：{figure_path}")
    return figure_path


if __name__ == "__main__":
    output_directory = main(Path(__file__).with_name("case.xml"))
    examine(output_directory)
