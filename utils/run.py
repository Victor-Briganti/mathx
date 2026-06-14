import argparse
import subprocess
from pathlib import Path

import variables
from plot import plot_bench


def create_dirs():
    Path(variables.REPORT_CYCLES_DIR).mkdir(parents=True, exist_ok=True)
    Path(variables.REPORT_ULP_DIR).mkdir(parents=True, exist_ok=True)


def execute_bench(verbose: bool):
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


def main() -> int:
    parser = argparse.ArgumentParser(description="Example program using argparse")
    parser.add_argument(
        "-b", "--benchmark", action="store_true", help="Execute the benchmarks command"
    )
    parser.add_argument("-g", "--graph", action="store_true", help="Generate the graph")
    parser.add_argument(
        "-v", "--verbose", action="store_true", help="Enable verbose output"
    )

    args = parser.parse_args()

    if args.benchmark:
        create_dirs()
        execute_bench(args.verbose)

    if args.graph:
        plot_bench()

    return 0


if __name__ == "__main__":
    raise SystemExit(main())

