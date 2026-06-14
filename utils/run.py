import argparse
import json
import subprocess
from pathlib import Path

import variables
from plot import plot_bench, plot_ulp
from ulp import calculate_precision


def create_dirs():
    Path(variables.REPORT_CYCLES_DIR).mkdir(parents=True, exist_ok=True)
    Path(variables.REPORT_ULP_DIR).mkdir(parents=True, exist_ok=True)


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
        "-v", "--verbose", action="store_true", help="Enable verbose output"
    )

    args = parser.parse_args()
    if args.benchmark or args.ulp:
        create_dirs()

    if args.benchmark:
        execute_bench(args.graph, args.verbose)

    if args.ulp:
        execute_precision(args.graph, args.verbose)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
