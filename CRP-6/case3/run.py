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

    countries = ["France", "Japan", "Republic of Korea", "Russian Federation", "Turkey", "United Kingdom", "USA/GA", "USA/INL", "TriMUSE"]
    sic_values = [104.6, 123.3, 104.38, 106.7, 104.2, 104.3, 104.5, 104.3, numerical["sic"] / 1e6] # 文献表 9.11，单位 MPa
    ipyc_values = [8.8, float("nan"), 8.78, 9.0, 8.7, 8.7, 9.3, 8.77, numerical["ipyc"] / 1e6] # 日本未提供 IPyC 结果
    positions = [0.4 * index for index in range(len(countries))]
    width = 0.14
    figure = Figure(figsize=(10.0, 6.0))
    FigureCanvasAgg(figure)
    axes = figure.subplots()
    sic_bars = axes.bar([position - width / 2 for position in positions], sic_values, width=width, color="#3C5488", edgecolor="black", linewidth=1.0, label="SiC", zorder=3)
    ipyc_bars = axes.bar([position + width / 2 for position in positions], ipyc_values, width=width, color="#800020", edgecolor="black", linewidth=1.0, label="IPyC", zorder=3)
    for bars, values in ((sic_bars, sic_values), (ipyc_bars, ipyc_values)):
        bars[-1].set_hatch("///") # TriMUSE 两种材料的柱子均添加斜线填充
        value_labels = [f"{value:g}" for value in values[:-1]] + [f"{values[-1]:.3f}"]
        axes.bar_label(bars, labels=value_labels, padding=6, fontsize=10)
    axes.axhline(references["sic"] / 1e6, color="#3C5488", linestyle="--", linewidth=1.5, label=f"SiC analytical: {references['sic'] / 1e6:.3f} MPa", zorder=4)
    axes.axhline(references["ipyc"] / 1e6, color="#800020", linestyle="--", linewidth=1.5, label=f"IPyC analytical: {references['ipyc'] / 1e6:.3f} MPa", zorder=4)
    axes.text(positions[1] + width / 2, 1.0, "N/A", ha="center", va="bottom", fontsize=10)
    sic_error = abs(numerical["sic"] / references["sic"] - 1.0) * 100.0
    ipyc_error = abs(numerical["ipyc"] / references["ipyc"] - 1.0) * 100.0
    axes.set_title(f"TriMUSE relative error: SiC {sic_error:.6f}%; IPyC {ipyc_error:.6f}%", pad=14)
    axes.set_ylabel("Maximum tangential stress (MPa)")
    axes.set_ylim(0.0, max(sic_values) * 1.16)
    axes.tick_params(axis="x", labelsize=12, length=0, pad=9)
    axes.set_xticks(positions, countries, rotation=30, ha="right", rotation_mode="anchor")
    axes.spines[["top", "right"]].set_visible(False)
    axes.legend(loc="upper right", fontsize=10, ncol=2)
    figure.tight_layout()
    figure_path = output_directory / "case3_stress_comparison.png"
    figure.savefig(figure_path)
    print(f"柱形对比图：{figure_path}")
    return figure_path


if __name__ == "__main__":
    output_directory = main(Path(__file__).with_name("case.xml"))
    examine(output_directory)
