from pathlib import Path
import argparse
import csv
import sys

project_directory = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(project_directory))
from trimuse.main import main
from trimuse.postprocess.plot_style import plot_style

@plot_style
def examine(output_directory: str | Path, case: str) -> Path:
    """按快中子注量绘制两层材料的切向应力最大值和最小值"""
    from matplotlib.figure import Figure
    from matplotlib.backends.backend_agg import FigureCanvasAgg

    output_directory = Path(output_directory)
    scalar_directory = output_directory / "scalar_properties"
    with (scalar_directory / "derived.fast_neutron_fluence.csv").open(encoding="utf-8", newline="") as stream:
        fluence_rows = list(csv.DictReader(stream))
    fluence = [float(row["global"]) / 1e25 for row in fluence_rows]
    stresses = {}
    for process in ("maximum", "minimum"):
        components = []
        for name in ("tangential_stress_1", "tangential_stress_2"):
            with (scalar_directory / f"{name}.region_{process}.csv").open(encoding="utf-8", newline="") as stream:
                components.append(list(csv.DictReader(stream)))
        reduction = max if process == "maximum" else min
        for region in ("sic", "ipyc"):
            stresses[region, process] = []
            for first, second in zip(*components):
                stresses[region, process].append(reduction(float(first[region]), float(second[region])) / 1e6)

    figure = Figure(figsize=(10.0, 5.0))
    FigureCanvasAgg(figure)
    axes = figure.subplots(1, 2)
    for axis, region, label, color in zip(axes, ("sic", "ipyc"), ("SiC", "IPyC"), ("#3C5488", "#800020")):
        axis.plot(fluence, stresses[region, "maximum"], color=color, linewidth=2.0, label="Region maximum")
        axis.plot(fluence, stresses[region, "minimum"], color=color, linewidth=2.0, linestyle="--", label="Region minimum")
        axis.axhline(0.0, color="#777777", linewidth=0.8, zorder=0)
        axis.set_title(label)
        axis.set_xlabel(r"Fast neutron fluence ($10^{25}$ n/m$^2$)")
        axis.set_ylabel("Tangential stress (MPa)")
        axis.spines[["top", "right"]].set_visible(False)
        axis.legend(fontsize=10)
        print(f"Case 4{case} {label} 末态切向应力范围：{stresses[region, 'minimum'][-1]:.6f} 至 {stresses[region, 'maximum'][-1]:.6f} MPa")
    figure.suptitle(f"CRP-6 Case 4{case}")
    figure.tight_layout()
    figure_path = output_directory / f"case4{case}_stress_history.png"
    figure.savefig(figure_path)
    print(f"应力历史图：{figure_path}")
    return figure_path


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="运行 CRP-6 Case 4a–4d")
    parser.add_argument("cases", nargs="*", choices=("a", "b", "c", "d"), help="指定子算例；省略时依次运行 a、b、c、d")
    arguments = parser.parse_args()
    for case in arguments.cases or ("a", "b", "c", "d"):
        output_directory = main(Path(__file__).with_name(f"case4{case}.xml"))
        examine(output_directory, case)
