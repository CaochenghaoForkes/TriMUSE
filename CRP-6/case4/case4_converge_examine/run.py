from pathlib import Path
import argparse
import csv
import json
import sys
from contextlib import redirect_stdout, redirect_stderr
from joblib import Parallel, delayed, parallel_config

project_directory = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(project_directory))
from trimuse.main import main
from trimuse.postprocess.plot_style import plot_style

DIRECTORY = Path(__file__).resolve().parent
SIZES = (20, 10, 5)
QUANTITIES = (
    ("IPyC–SiC interface: radial", "ipyc_sic.sic", ("radial_stress",), "interface_radial"),
    ("IPyC inner surface: tangential", "buffer_ipyc.ipyc", ("tangential_stress_1", "tangential_stress_2"), "ipyc_tangential"),
    ("SiC inner surface: tangential", "ipyc_sic.sic", ("tangential_stress_1", "tangential_stress_2"), "sic_tangential"),
)


def run_case(size: float, postprocess_only: bool) -> Path:
    if postprocess_only:
        return max(DIRECTORY.glob(f"output_mesh_{size}um/seed_*"), key=lambda path: path.stat().st_mtime)
    with (DIRECTORY / f"mesh_{size}um.log").open("w", encoding="utf-8") as stream:
        with redirect_stdout(stream), redirect_stderr(stream):
            directory = main(DIRECTORY / f"case4d_mesh_{size}um.xml")
    print(f"Finished h={size} um: {directory}", flush=True)
    return directory


def read_results(directory: Path) -> tuple[list[float], dict, dict]:
    scalar = directory / "scalar_properties"
    with (scalar / "assembly.fast_neutron_fluence.csv").open(encoding="utf-8", newline="") as stream:
        fluence_rows = list(csv.DictReader(stream))
    fluence = [float(row["global"]) / 1e25 for row in fluence_rows]
    samples = {}
    for name in ("radial_stress", "tangential_stress_1", "tangential_stress_2"):
        for operation in ("minimum", "maximum", "average"):
            with (scalar / f"{name}.interface_{operation}.csv").open(encoding="utf-8", newline="") as stream:
                samples[name, operation] = list(csv.DictReader(stream))
    curves = {}
    for label, column, names, key in QUANTITIES:
        values = {operation: [] for operation in ("minimum", "maximum", "average", "range")}
        for index in range(len(fluence)):
            minimum = min(float(samples[name, "minimum"][index][column]) for name in names) / 1e6
            maximum = max(float(samples[name, "maximum"][index][column]) for name in names) / 1e6
            average = sum(float(samples[name, "average"][index][column]) for name in names) / len(names) / 1e6
            for operation, value in (("minimum", minimum), ("maximum", maximum), ("average", average), ("range", maximum - minimum)):
                values[operation].append(value)
        curves[key] = values
    text = (directory / "simulation_report.txt").read_text(encoding="utf-8")
    summary = json.JSONDecoder().raw_decode(text.split("[simulation_summary]", 1)[1].lstrip())[0]
    return fluence, curves, summary


@plot_style
def examine(directories: list[Path]) -> None:
    from matplotlib.figure import Figure
    from matplotlib.backends.backend_agg import FigureCanvasAgg

    results = [read_results(directory) for directory in directories]
    colors = ("#4477AA", "#EE6677", "#228833")
    summary_rows = []
    for size, (fluence, curves, summary) in zip(SIZES, results):
        row = {"mesh_size_um": size, "domain_element_count": summary["mesh"]["domain_element_count"]}
        fields = ["fluence_1e25_n_m2"]
        for label, column, names, key in QUANTITIES:
            for operation in ("minimum", "maximum", "average", "range"):
                fields.append(f"{key}_{operation}_MPa")
            row[f"{key}_final_range_MPa"] = curves[key]["range"][-1]
            row[f"{key}_peak_range_MPa"] = max(curves[key]["range"])
            row[f"{key}_final_average_MPa"] = curves[key]["average"][-1]
        summary_rows.append(row)
        with (DIRECTORY / f"mesh_{size}um_history.csv").open("w", encoding="utf-8", newline="") as stream:
            writer = csv.writer(stream)
            writer.writerow(fields)
            for index, value in enumerate(fluence):
                output = [value]
                for label, column, names, key in QUANTITIES:
                    for operation in ("minimum", "maximum", "average", "range"):
                        output.append(curves[key][operation][index])
                writer.writerow(output)
    with (DIRECTORY / "mesh_convergence_summary.csv").open("w", encoding="utf-8", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(summary_rows[0]))
        writer.writeheader()
        writer.writerows(summary_rows)
    for operation, ylabel, filename in (("range", "Maximum − minimum (MPa)", "stress_range_comparison.png"), ("average", "Surface average stress (MPa)", "stress_average_comparison.png")):
        figure = Figure(figsize=(14.5, 5.2))
        FigureCanvasAgg(figure)
        axes = figure.subplots(1, 3)
        for axis, (label, column, names, key) in zip(axes, QUANTITIES):
            for size, color, (fluence, curves, summary) in zip(SIZES, colors, results):
                count = summary["mesh"]["domain_element_count"]
                axis.plot(fluence, curves[key][operation], color=color, linewidth=1.8, marker="o", markersize=3.5, markevery=5, label=f"h = {size} μm (N = {count})")
            axis.set_title(label, fontsize=13, pad=10)
            axis.set_xlabel(r"Fast neutron fluence ($10^{25}$ n/m$^2$)", fontsize=13)
            axis.set_ylabel(ylabel, fontsize=13)
            axis.set_xlim(0.0, 3.0)
            axis.set_xticks([0.0, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0])
            if operation == "range":
                axis.set_ylim(bottom=0.0)
            axis.tick_params(labelsize=11)
            axis.spines[["top", "right"]].set_visible(False)
            axis.grid(axis="y", color="#dddddd", linewidth=0.6, alpha=0.7)
        handles, labels = axes[0].get_legend_handles_labels()
        figure.legend(handles, labels, loc="lower center", ncol=len(SIZES), fontsize=11)
        figure.tight_layout(rect=(0.0, 0.11, 1.0, 1.0))
        figure.savefig(DIRECTORY / filename)
    for row in summary_rows:
        print(row, flush=True)
    print(f"Comparison figures and CSVs: {DIRECTORY}", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Case 4d 三档网格收敛性检查")
    parser.add_argument("--postprocess-only", action="store_true", help="只读取已有结果并重画对比图")
    arguments = parser.parse_args()
    with parallel_config(backend="loky", inner_max_num_threads=1):
        directories = Parallel(n_jobs=len(SIZES))(delayed(run_case)(size, arguments.postprocess_only) for size in SIZES)
    examine(directories)
