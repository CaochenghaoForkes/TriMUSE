from pathlib import Path
import argparse
import csv
import sys
from joblib import Parallel, delayed, parallel_config

project_directory = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(project_directory))
from trimuse.main import main
from trimuse.postprocess.plot_style import plot_style

def read_literature_curves(case: str) -> dict:
    """读取统一文献 CSV，按应力位置和机构整理当前算例"""
    curves = {}
    with Path(__file__).with_name("literature_curves.csv").open(encoding="utf-8", newline="") as stream:
        for row in csv.DictReader(stream):
            if row["case"] != f"4{case}":
                continue
            key = row["quantity"], row["institution"]
            curves.setdefault(key, []).append((float(row["fluence_1e25_n_m2"]), float(row["stress_MPa"])))
    return curves


@plot_style
def examine(output_directory: str | Path, case: str) -> Path:
    """按注量比较 TriMUSE 界面平均应力与文献矢量图提取的曲线"""
    from matplotlib.figure import Figure
    from matplotlib.backends.backend_agg import FigureCanvasAgg
    from matplotlib.lines import Line2D

    output_directory = Path(output_directory)
    scalar_directory = output_directory / "scalar_properties"
    with (scalar_directory / "assembly.fast_neutron_fluence.csv").open(encoding="utf-8", newline="") as stream:
        fluence_rows = list(csv.DictReader(stream))
    fluence = [float(row["global"]) / 1e25 for row in fluence_rows]
    data = {}
    for name in ("radial_stress", "tangential_stress_1", "tangential_stress_2"):
        with (scalar_directory / f"{name}.interface_average.csv").open(encoding="utf-8", newline="") as stream:
            data[name] = list(csv.DictReader(stream))
    literature = read_literature_curves(case)
    styles = {
        "USA/INL": ("#4477AA", "o"),
        "USA/GA": ("#66CCEE", "s"),
        "France": ("#AA3377", "^"),
        "United Kingdom": ("#CCBB44", "v"),
        "Russian Federation": ("#EE6677", "D"),
        "Republic of Korea": ("#228833", "P"),
        "Japan": ("#8855AA", "X"),
        "Turkey": ("#BB7733", "<"),
        "OTHER": ("#888888", ">"),
    }
    quantities = (
        ("IPyC–SiC interface", "ipyc_sic.sic", ("radial_stress",), "Radial stress (MPa)", "interface_radial", "interface_radial_stress_MPa"),
        ("IPyC inner surface", "buffer_ipyc.ipyc", ("tangential_stress_1", "tangential_stress_2"), "Tangential stress (MPa)", "ipyc_tangential", "ipyc_inner_tangential_stress_MPa"),
        ("SiC inner surface", "ipyc_sic.sic", ("tangential_stress_1", "tangential_stress_2"), "Tangential stress (MPa)", "sic_tangential", "sic_inner_tangential_stress_MPa"),
    )
    figure = Figure(figsize=(14.5, 5.8))
    FigureCanvasAgg(figure)
    axes = figure.subplots(1, 3)
    curves = []
    for axis, (label, column, names, ylabel, quantity, csv_name) in zip(axes, quantities):
        values = []
        for index in range(len(fluence)):
            values.append(sum(float(data[name][index][column]) for name in names) / len(names) / 1e6)
        curves.append(values)
        for institution, (color, marker) in styles.items():
            key = quantity, institution
            if key not in literature:
                continue
            points = literature[key]
            x, y = zip(*points)
            axis.plot(x, y, color=color, linestyle="--", linewidth=0.9, marker=marker, markersize=4.0,
                      markerfacecolor="white", markeredgewidth=0.8, markevery=max(1, len(points) // 16), alpha=0.85)
        axis.plot(fluence, values, color="#222222", linewidth=2.1, zorder=10)
        axis.axhline(0.0, color="#999999", linewidth=0.7, zorder=0)
        axis.set_title(label, fontsize=15, pad=12)
        axis.set_xlabel(r"Fast neutron fluence ($10^{25}$ n/m$^2$)", fontsize=13)
        axis.set_ylabel(ylabel, fontsize=14)
        axis.set_xlim(0.0, 3.0)
        axis.set_xticks([0.0, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0])
        axis.tick_params(labelsize=12)
        axis.spines[["top", "right"]].set_visible(False)
        axis.grid(axis="y", color="#dddddd", linewidth=0.6, alpha=0.6)
        print(f"Case 4{case} {label}：TriMUSE 末态平均应力 {values[-1]:.6f} MPa")
    handles = [Line2D([], [], color="#222222", linewidth=2.1, label="TriMUSE")]
    for institution, (color, marker) in styles.items():
        if any(key[1] == institution for key in literature):
            handles.append(Line2D([], [], color=color, linestyle="--", linewidth=0.9, marker=marker,
                                  markersize=4, markerfacecolor="white", label=institution))
    figure.tight_layout(rect=(0.0, 0.19, 1.0, 1.0))
    figure.legend(handles=handles, loc="lower center", bbox_to_anchor=(0.5, 0.015), ncol=5, fontsize=11,
                  handlelength=2.5, columnspacing=1.6)
    figure_path = output_directory / f"case4{case}_stress_history.png"
    figure.savefig(figure_path)
    csv_path = output_directory / f"case4{case}_stress_history.csv"
    with csv_path.open("w", encoding="utf-8", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(["cycle", "time_s", "fluence_1e25_n_m2"] + [quantity[-1] for quantity in quantities])
        for index, row in enumerate(fluence_rows):
            writer.writerow([row["cycle"], row["time"], fluence[index]] + [curve[index] for curve in curves])
    print(f"应力历史对比图：{figure_path}")
    print(f"TriMUSE 对比数据：{csv_path}")
    return figure_path


def run_case(case: str, postprocess_only: bool) -> None:
    """在独立进程中完成单个算例的计算与对比绘图"""
    if postprocess_only:
        output_directory = max(Path(__file__).parent.glob(f"output4{case}/seed_*"), key=lambda path: path.stat().st_mtime)
    else:
        output_directory = main(Path(__file__).with_name(f"case4{case}.xml"))
    examine(output_directory, case)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="运行 CRP-6 Case 4a–4d")
    parser.add_argument("cases", nargs="*", choices=("a", "b", "c", "d"), help="指定子算例；省略时并行运行 a、b、c、d")
    parser.add_argument("--postprocess-only", action="store_true", help="只读取各算例最近的输出目录并重画对比图")
    arguments = parser.parse_args()
    cases = arguments.cases or ("a", "b", "c", "d")
    with parallel_config(backend="loky", inner_max_num_threads=1):
        Parallel(n_jobs=4)(delayed(run_case)(case, arguments.postprocess_only) for case in cases)
