import argparse
import csv
import json
import subprocess
import sys
from pathlib import Path
from statistics import mean, median, stdev

import script.variables as variables
from script.plot import plot_bench, plot_ulp
from script.ulp import (
    calculate_precision,
    load_absolute_error_samples,
    load_relative_error_samples,
    load_ulp_samples,
)


def create_dirs():
    Path(variables.REPORT_CYCLES_DIR).mkdir(parents=True, exist_ok=True)
    Path(variables.REPORT_ULP_DIR).mkdir(parents=True, exist_ok=True)


def load_benchmark_report(report_path: Path) -> dict[str, object] | None:
    try:
        with open(report_path, "r", encoding="utf-8") as file:
            return json.load(file)
    except json.JSONDecodeError as error:
        print(
            f"Warning: skipping malformed benchmark report {report_path}: {error}",
            file=sys.stderr,
        )
        return None


def export_csv(verbose: bool) -> Path:
    rows: dict[tuple[str, str], dict[str, str | float | int]] = {}

    def get_row(function_name: str, numeric_type: str) -> dict[str, str | float | int]:
        key = (function_name, numeric_type)
        if key not in rows:
            rows[key] = {
                "Function": function_name,
                "Type": numeric_type,
                "CPU Time (Median)": 0.0,
                "Real Time (Median)": 0.0,
                "CPU Time (Std. Dev.)": 0.0,
                "Real Time (Std. Dev.)": 0.0,
                "ULP Mean": 0.0,
                "ULP Median": 0.0,
                "ULP Std. Dev.": 0.0,
                "ULP Max": 0.0,
                "Absolute Diff Mean": 0.0,
                "Absolute Diff Median": 0.0,
                "Absolute Diff Max": 0.0,
                "Relative Diff Mean": 0.0,
                "Relative Diff Median": 0.0,
                "Relative Diff Max": 0.0,
            }
        return rows[key]

    for numeric_type in ("double", "float"):
        for func in variables.TRIG_FUNCTIONS:
            get_row(func.removeprefix("bench_"), numeric_type)

    for report_name, numeric_type in (
        (variables.BENCH, "double"),
        (variables.BENCHF, "float"),
    ):
        report_path = Path(variables.REPORT_CYCLES_DIR) / f"{report_name}.json"
        if not report_path.is_file():
            continue

        data = load_benchmark_report(report_path)
        if data is None:
            continue

        for bench in data.get("benchmarks", []):
            name = bench.get("name", "")

            for func in variables.TRIG_FUNCTIONS:
                function_name = func.removeprefix("bench_")
                row = get_row(function_name, numeric_type)

                if name == f"{func}_median":
                    row["CPU Time (Median)"] = bench.get("cpu_time", 0.0)
                    row["Real Time (Median)"] = bench.get("real_time", 0.0)
                elif name == f"{func}_stddev":
                    row["CPU Time (Std. Dev.)"] = bench.get("cpu_time", 0.0)
                    row["Real Time (Std. Dev.)"] = bench.get("real_time", 0.0)

    for use_float, numeric_type in ((False, "double"), (True, "float")):
        try:
            ulp_samples = load_ulp_samples(variables.TRIG_FUNCTIONS, use_float)
        except FileNotFoundError:
            ulp_samples = {}

        try:
            absolute_samples = load_absolute_error_samples(
                variables.TRIG_FUNCTIONS, use_float
            )
        except FileNotFoundError:
            absolute_samples = {}

        try:
            relative_samples = load_relative_error_samples(
                variables.TRIG_FUNCTIONS, use_float
            )
        except FileNotFoundError:
            relative_samples = {}

        for sample_name, values in ulp_samples.items():
            function_name = sample_name.removesuffix("_float")
            row = get_row(function_name, numeric_type)
            row["ULP Mean"] = mean(values)
            row["ULP Median"] = median(values)
            row["ULP Std. Dev."] = stdev(values) if len(values) > 1 else 0.0
            row["ULP Max"] = max(values, default=0.0)

        for sample_name, values in absolute_samples.items():
            function_name = sample_name.removesuffix("_float")
            row = get_row(function_name, numeric_type)
            row["Absolute Diff Mean"] = mean(values)
            row["Absolute Diff Median"] = median(values)
            row["Absolute Diff Max"] = max(values, default=0.0)

        for sample_name, values in relative_samples.items():
            function_name = sample_name.removesuffix("_float")
            row = get_row(function_name, numeric_type)
            row["Relative Diff Mean"] = mean(values)
            row["Relative Diff Median"] = median(values)
            row["Relative Diff Max"] = max(values, default=0.0)

    if not rows:
        raise FileNotFoundError("No benchmark or precision reports available to export")

    output_path = Path("report") / "summary.csv"
    fieldnames = [
        "Function",
        "Type",
        "CPU Time (Median)",
        "Real Time (Median)",
        "CPU Time (Std. Dev.)",
        "Real Time (Std. Dev.)",
        "ULP Mean",
        "ULP Median",
        "ULP Std. Dev.",
        "ULP Max",
        "Absolute Diff Mean",
        "Absolute Diff Median",
        "Absolute Diff Max",
        "Relative Diff Mean",
        "Relative Diff Median",
        "Relative Diff Max",
    ]

    with open(output_path, "w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file)
        writer.writerow(fieldnames)
        for row in sorted(
            rows.values(), key=lambda item: (item["Type"], item["Function"])
        ):
            writer.writerow(
                [
                    row["Function"],
                    row["Type"],
                    row["CPU Time (Median)"],
                    row["Real Time (Median)"],
                    row["CPU Time (Std. Dev.)"],
                    row["Real Time (Std. Dev.)"],
                    row["ULP Mean"],
                    row["ULP Median"],
                    row["ULP Std. Dev."],
                    row["ULP Max"],
                    row["Absolute Diff Mean"],
                    row["Absolute Diff Median"],
                    row["Absolute Diff Max"],
                    row["Relative Diff Mean"],
                    row["Relative Diff Median"],
                    row["Relative Diff Max"],
                ]
            )

    if verbose:
        print(output_path)

    return output_path


def execute_bench(graph: bool, verbose: bool):
    path = Path(variables.BENCH_DIR)

    if not path.exists():
        raise FileNotFoundError(f"Directory does not exist: {variables.BENCH_DIR}")

    if not path.is_dir():
        raise NotADirectoryError(f"Path is not a directory: {variables.BENCH_DIR}")

    bench_file = path / variables.BENCH

    if not bench_file.is_file():
        raise FileNotFoundError(
            f"Benchmark file does not exist or is not a file: {bench_file}"
        )

    benchf_file = path / variables.BENCHF
    if not benchf_file.is_file():
        raise FileNotFoundError(
            f"Benchmark Float file does not exist or is not a file: {benchf_file}"
        )

    output = None if verbose else subprocess.DEVNULL

    subprocess.run(
        [
            str(bench_file),
            "--benchmark_format=json",
            "--benchmark_repetitions=10",
            "--benchmark_display_aggregates_only=true",
            f"--benchmark_out={variables.REPORT_CYCLES_DIR}/{variables.BENCH}.json",
        ],
        check=True,
        stdout=output,
    )

    subprocess.run(
        [
            str(benchf_file),
            "--benchmark_format=json",
            "--benchmark_repetitions=10",
            "--benchmark_display_aggregates_only=true",
            f"--benchmark_out={variables.REPORT_CYCLES_DIR}/{variables.BENCHF}.json",
        ],
        check=True,
        stdout=output,
    )

    if graph:
        plot_bench()


def execute_precision(graph: bool, verbose: bool):
    data = calculate_precision()
    if verbose:
        print(json.dumps(data))

    if graph:
        plot_ulp()


def main() -> int:
    parser = argparse.ArgumentParser(description="Example program using argparse")
    parser.add_argument(
        "-b", "--benchmark", action="store_true", help="Execute the cycles benchmarks"
    )
    parser.add_argument(
        "-u", "--ulp", action="store_true", help="Execute the precision benchmark"
    )
    parser.add_argument("-g", "--graph", action="store_true", help="Generate the graph")
    parser.add_argument(
        "-c", "--csv", action="store_true", help="Generate a CSV summary report"
    )
    parser.add_argument(
        "-v", "--verbose", action="store_true", help="Enable verbose output"
    )

    args = parser.parse_args()
    if args.benchmark or args.ulp or args.csv:
        create_dirs()

    if args.benchmark:
        execute_bench(args.graph, args.verbose)

    if args.ulp:
        execute_precision(args.graph, args.verbose)

    if args.csv:
        export_csv(args.verbose)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
