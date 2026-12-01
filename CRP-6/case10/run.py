from pathlib import Path
import argparse
import csv
import sys

project_directory = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(project_directory))
from trimuse.main import main
from trimuse.postprocess.plot_style import plot_style

def read_literature_curves() -> dict:
    """读取统一文献 CSV，按应力位置和机构整理Case 10"""
    curves = {}
    with Path(__file__).with_name("literature_curves.csv").open(encoding="utf-8", newline="") as stream:
        for row in csv.DictReader(stream):
            if row["case"] != "10":
                continue
            key = row["quantity"], row["institution"]
            curves.setdefault(key, []).append((float(row["burnup_percent_fima"]), float(row["value_MPa"])))
    return curves


@plot_style
def examine(output_directory: str | Path) -> Path:
    """按燃耗比较总压和 SiC 切向应力，分别展示计算内外表面值"""
    from matplotlib.figure import Figure
    from matplotlib.backends.backend_agg import FigureCanvasAgg
    from matplotlib.lines import Line2D

    output_directory = Path(output_directory)
    scalar_directory = output_directory / "scalar_properties"
    def read_rows(name):
        with (scalar_directory / f"{name}.csv").open(encoding="utf-8", newline="") as stream:
            return list(csv.DictReader(stream))

    burnup_rows = read_rows("assembly.burnup_fima_fraction")
    burnup = [float(row["kernel"]) * 100.0 for row in burnup_rows]
    pressure = [float(row["buffer"]) / 1e6 for row in read_rows("assembly.internal_gas_pressure")]
    data = {name: read_rows(f"{name}.interface_average") for name in ("tangential_stress_1", "tangential_stress_2")}
    stress = {}
    for side, column in (("inner", "ipyc_sic.sic"), ("outer", "sic_opyc.sic")):
        stress[side] = []
        for index in range(len(burnup)):
            stress[side].append(sum(float(rows[index][column]) for rows in data.values()) / 2.0 / 1e6)
    literature = read_literature_curves()
    styles = {
        "USA/INL": ("#4477AA", "o"),
        "USA/GA": ("#66CCEE", "s"),
        "France": ("#AA3377", "^"),
        "United Kingdom": ("#CCBB44", "v"),
        "Russian Federation": ("#EE6677", "D"),
        "Republic of Korea": ("#228833", "P"),
        "Japan": ("#8855AA", "X"),
        "Turkey": ("#BB7733", "<"),
        "Germany": ("#777777", ">"),
    }
    quantities = (
        ("Total gas pressure", "total_gas_pressure", "Pressure (MPa)"),
        ("SiC tangential stress", "sic_tangential_stress", "Tangential stress (MPa)"),
    )
    figure = Figure(figsize=(10.5, 5.2))
    FigureCanvasAgg(figure)
    axes = figure.subplots(1, 2)
    for axis, (label, quantity, ylabel) in zip(axes, quantities):
        for institution, (color, marker) in styles.items():
            key = quantity, institution
            if key not in literature:
                continue
            points = literature[key]
            x, y = zip(*points)
            axis.plot(x, y, color=color, linestyle="--", linewidth=0.9, marker=marker, markersize=4.0,
                      markerfacecolor="white", markeredgewidth=0.8, markevery=max(1, len(points) // 16), alpha=0.85)
        if quantity == "total_gas_pressure":
            axis.plot(burnup, pressure, color="#222222", linewidth=2.1, zorder=10)
        else:
            axis.plot(burnup, stress["inner"], color="#222222", linewidth=2.1, zorder=10)
            axis.plot(burnup, stress["outer"], color="#222222", linewidth=1.6, linestyle=":", zorder=10)
        axis.axhline(0.0, color="#999999", linewidth=0.7, zorder=0)
        axis.set_title(label, fontsize=15, pad=12)
        axis.set_xlabel("Burnup (% FIMA)", fontsize=13)
        axis.set_ylabel(ylabel, fontsize=14)
        axis.set_xlim(0.0, 10.0)
        axis.set_xticks([0, 2, 4, 6, 8, 10])
        axis.tick_params(labelsize=12)
        axis.spines[["top", "right"]].set_visible(False)
        axis.grid(axis="y", color="#dddddd", linewidth=0.6, alpha=0.6)

    handles = [Line2D([], [], color="#222222", linewidth=2.1, label="TriMUSE")]
    handles.append(Line2D([], [], color="#222222", linewidth=1.6, linestyle=":", label="TriMUSE (SiC outer)"))
    for institution, (color, marker) in styles.items():
        if any(key[1] == institution for key in literature):
            handles.append(Line2D([], [], color=color, linestyle="--", linewidth=0.9, marker=marker,
                                  markersize=4, markerfacecolor="white", label=institution))
    figure.tight_layout(rect=(0.0, 0.20, 1.0, 1.0), pad=0.6)
    figure.legend(handles=handles, loc="lower center", bbox_to_anchor=(0.5, 0.005), ncol=5, fontsize=10,
                  handlelength=2.5, columnspacing=1.1)
    figure_path = output_directory / f"case10_pressure_stress_history.png"
    figure.savefig(figure_path, bbox_inches="tight", pad_inches=0.05)
    csv_path = output_directory / f"case10_pressure_stress_history.csv"
    with csv_path.open("w", encoding="utf-8", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(["cycle", "time_s", "burnup_percent_fima", "total_gas_pressure_MPa", "sic_inner_tangential_stress_MPa", "sic_outer_tangential_stress_MPa"])
        for index, row in enumerate(burnup_rows):
            writer.writerow([row["cycle"], row["time"], burnup[index], pressure[index], stress["inner"][index], stress["outer"][index]])
    print(f"末态：总压 {pressure[-1]:.6f} MPa，SiC 内表面 {stress['inner'][-1]:.6f} MPa，外表面 {stress['outer'][-1]:.6f} MPa")
    print(f"应力历史对比图：{figure_path}")
    print(f"TriMUSE 对比数据：{csv_path}")
    return figure_path


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="运行 CRP-6 Case 10 并绘制文献对比图")
    parser.add_argument("--postprocess-only", action="store_true", help="只读取最近的结果并绘图")
    arguments = parser.parse_args()
    if arguments.postprocess_only:
        output_directory = max(Path(__file__).parent.glob("output/seed_*"), key=lambda path: path.stat().st_mtime)
    else:
        output_directory = main(Path(__file__).with_name("case.xml"))
    examine(output_directory)
