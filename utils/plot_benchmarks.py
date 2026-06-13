#!/usr/bin/env -S uv run --with matplotlib

# /// script
# requires-python = ">=3.12"
# dependencies = [
#   "matplotlib>=3.9",
# ]
# ///

from __future__ import annotations

import argparse
import json
from pathlib import Path

import matplotlib.pyplot as plt


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Generate a bar chart from Google Benchmark JSON.")
    parser.add_argument("input", type=Path, help="Path to the benchmark JSON file.")
    parser.add_argument(
        "--output",
        type=Path,
        default=Path("benchmark-results.png"),
        help="Output image path.",
    )
    return parser.parse_args()


def main() -> int:
    args = parse_args()
    data = json.loads(args.input.read_text(encoding="utf-8"))

    benchmarks = [entry for entry in data.get("benchmarks", []) if entry.get("run_type") == "iteration"]
    if not benchmarks:
        raise SystemExit("No benchmark iteration data found in the input JSON.")

    names = [entry["name"] for entry in benchmarks]
    cpu_times = [entry["cpu_time"] for entry in benchmarks]

    figure, axis = plt.subplots(figsize=(10, 6))
    axis.bar(names, cpu_times)
    axis.set_title("Benchmark CPU Time")
    axis.set_xlabel("Benchmark")
    axis.set_ylabel("CPU time (ns)")
    axis.tick_params(axis="x", rotation=20)
    figure.tight_layout()
    figure.savefig(args.output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
