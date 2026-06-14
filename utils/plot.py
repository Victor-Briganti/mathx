import json
from pathlib import Path
from typing import Any

import matplotlib.pyplot as plt
import numpy as np
import variables


def load_file(bench: str) -> dict[str, Any]:
    path = Path(f"{variables.REPORT_CYCLES_DIR}/{bench}.json")

    with open(path, "r", encoding="utf-8") as file:
        data = json.load(file)

    return data


def load_data(data: dict[str, Any], function_list: list[str]) -> dict[str, Any]:
    results = {}

    for func in function_list:
        key_name = func.replace("bench_", "")

        if key_name == "std_sin":
            key_name = "sin_std"

        results[key_name] = {"median": {}, "stddev": {}}

    for bench in data.get("benchmarks", []):
        name = bench["name"]

        for func in function_list:
            if name.startswith(func):
                key_name = func.replace("bench_", "")
                if key_name == "std_sin":
                    key_name = "sin_std"

                if name == f"{func}_median":
                    results[key_name]["median"]["cpu_time"] = bench["cpu_time"]
                    results[key_name]["median"]["real_time"] = bench["real_time"]

                elif name == f"{func}_stddev":
                    results[key_name]["stddev"]["cpu_time"] = bench["cpu_time"]
                    results[key_name]["stddev"]["real_time"] = bench["real_time"]

    return results


FULL_NAME = {
    "tan": "Tangent",
    "cos": "Cosine",
    "sin": "Sine",
    "tanf": "Tangent",
    "cosf": "Cosine",
    "sinf": "Sine",
}


def normalize_trig_name(name: str) -> str:
    if name.endswith("f") and name[:-1] in {"sin", "cos", "tan"}:
        return name[:-1]

    return name


def generate_graph(data: [str, Any], functions: [str]):
    out_dir = Path(variables.REPORT_CYCLES_DIR)
    out_dir.mkdir(parents=True, exist_ok=True)

    cmap = plt.get_cmap("tab10")

    for trig in functions:
        normalized_trig = normalize_trig_name(trig)
        valid_bases = [normalized_trig, f"{normalized_trig}x"]
        variants = [
            k for k in data.keys() if any(part in valid_bases for part in k.split("_"))
        ]

        if not variants:
            continue

        cpu_medians = [data[v].get("median", {}).get("cpu_time", 0) for v in variants]
        cpu_stddevs = [data[v].get("stddev", {}).get("cpu_time", 0) for v in variants]

        barWidth = 0.5
        r1 = np.arange(len(variants))
        bar_colors = [cmap(i % cmap.N) for i in range(len(variants))]

        plt.figure(figsize=(8, 6))
        plt.bar(
            r1,
            cpu_medians,
            width=barWidth,
            color=bar_colors,
            edgecolor="black",
            yerr=cpu_stddevs,
            capsize=7,
        )

        plt.xticks(r1, variants)
        plt.ylabel("CPU Time")
        plt.title(f"CPU Time Benchmark Results for {FULL_NAME[trig]}")

        save_path = out_dir / f"{trig}_benchmark.pdf"
        plt.savefig(save_path, format="pdf", bbox_inches="tight")
        plt.close()


def plot_bench():
    bench = load_file(variables.BENCH)
    data = load_data(bench, variables.TRIG_FUNCTIONS)
    generate_graph(data, ["sin", "cos", "tan"])

    benchf = load_file(variables.BENCHF)
    dataf = load_data(benchf, variables.TRIG_FUNCTIONS)
    generate_graph(dataf, ["sinf", "cosf", "tanf"])
