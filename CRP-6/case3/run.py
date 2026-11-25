from pathlib import Path
import csv
import sys

project_directory = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(project_directory))
from trimuse.main import main
from trimuse.postprocess.plot_style import plot_style

@plot_style
def examine(output_directory: str | Path = Path(__file__).with_name("output") / "seed_20261125") -> Path:
    """比较最后一帧 SiC 与 IPyC 积分点峰值与文献参考切向应力"""
    from matplotlib.figure import Figure
    from matplotlib.backends.backend_agg import FigureCanvasAgg

    output_directory = Path(output_directory)
    numerical = {}
    last_rows = {}
    for region in ("sic", "ipyc"):
        tangential_maxima = []
        for name in ("tangential_stress_1", "tangential_stress_2"):
            csv_path = output_directory / "scalar_properties" / f"{name}.region_maximum.csv"
            with csv_path.open(encoding="utf-8", newline="") as stream:
                rows = list(csv.DictReader(stream))
            tangential_maxima.append(float(rows[-1][region]))
        numerical[region] = max(tangential_maxima) # 球对称时两个切向应力相等，离散后取两者较大的峰值
        last_rows[region] = rows[-1]

    references = {"sic": 104.382e6, "ipyc": 8.779e6}
    labels = {"sic": "SiC", "ipyc": "IPyC"}
    for region in ("sic", "ipyc"):
        reference = references[region]
        value = numerical[region]
        difference = value - reference
        relative_difference = difference / reference * 100.0
        row = last_rows[region]
        print(f"{labels[region]} 文献参考值：{reference / 1e6:.9f} MPa")
        print(f"{labels[region]} TriMUSE：{value / 1e6:.9f} MPa（cycle={row['cycle']}，t={row['time']} s）")
        print(f"{labels[region]} 差值（TriMUSE − 参考值）：{difference:.6f} Pa = {difference / 1e6:.9f} MPa")
        print(f"{labels[region]} 相对差值：{relative_difference:+.6f}%")

    figure = Figure(figsize=(10.0, 4.8))
    FigureCanvasAgg(figure)
    axes = figure.subplots(1, 2)
    for axis, region in zip(axes, ("sic", "ipyc")):
        reference = references[region] / 1e6
        value = numerical[region] / 1e6
        values = [reference, value]
        bars = axis.bar(["Analytical", "TriMUSE"], values, width=0.55, color=["#3C5488", "#E64B35"], zorder=3)
        axis.bar_label(bars, labels=[f"{item:.6f}" for item in values], padding=6, fontsize=12)
        axis.set_title(f"{labels[region]} maximum tangential stress", pad=10)
        axis.set_ylabel("Stress (MPa)")
        axis.set_ylim(0.0, max(values) * 1.2)
        axis.grid(axis="y", alpha=0.2, zorder=0)
        axis.spines[["top", "right"]].set_visible(False)
        relative_difference = (value - reference) / reference * 100.0
        axis.text(0.5, 0.96, f"Relative difference: {relative_difference:+.6f}%", transform=axis.transAxes, ha="center", va="top", fontsize=11)
    figure.suptitle("CRP-6 Case 3", fontsize=16, y=0.98)
    figure.tight_layout(rect=(0.0, 0.0, 1.0, 0.93))
    figure_path = output_directory / "case3_stress_comparison.png"
    figure.savefig(figure_path)
    print(f"柱形对比图：{figure_path}")
    return figure_path


if __name__ == "__main__":
    output_directory = main(Path(__file__).with_name("case.xml"))
    examine(output_directory)
