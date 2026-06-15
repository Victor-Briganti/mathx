import json
from pathlib import Path
from statistics import median
from typing import Any

import matplotlib.pyplot as plt
import numpy as np

import script.variables as variables
from script.ulp import load_absolute_error_samples, load_ulp_samples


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


def format_variant_label(name: str) -> str:
    if name == "sin_std":
        return "std_sin"

    return name


def save_bar_graph(
    labels: list[str],
    medians: list[float],
    title: str,
    save_path: Path,
    ylabel: str = "CPU Time",
    yscale: str = "linear",
    errors: list[float] | list[list[float]] | None = None,
) -> None:
    cmap = plt.get_cmap("tab10")
    positions = np.arange(len(labels))
    colors = [cmap(index % cmap.N) for index in range(len(labels))]

    width = max(8, len(labels) * 1.2)
    _, axis = plt.subplots(figsize=(width, 6))
    axis.bar(
        positions,
        medians,
        width=0.6,
        color=colors,
        edgecolor="black",
        yerr=errors,
        capsize=7 if errors is not None else 0,
    )

    axis.set_xticks(positions)
    axis.set_xticklabels(labels, rotation=30, ha="right")
    axis.set_ylabel(ylabel)
    axis.set_title(title)
    axis.set_yscale(yscale)
    axis.grid(axis="y", linestyle="--", linewidth=0.5, alpha=0.5)

    plt.tight_layout()
    plt.savefig(save_path, format="pdf", bbox_inches="tight")
    plt.close()


def generate_graph(data: [str, Any], functions: [str]):
    out_dir = Path(variables.REPORT_CYCLES_DIR)
    out_dir.mkdir(parents=True, exist_ok=True)

    for trig in functions:
        normalized_trig = normalize_trig_name(trig)
        valid_bases = [normalized_trig, f"{normalized_trig}x"]
        variants = [
            k for k in data.keys() if any(part in valid_bases for part in k.split("_"))
        ]

        if not variants:
            continue

        cpu_medians = [
            data[variant].get("median", {}).get("cpu_time", 0) for variant in variants
        ]
        cpu_stddevs = [
            data[variant].get("stddev", {}).get("cpu_time", 0) for variant in variants
        ]
        labels = [format_variant_label(variant) for variant in variants]

        save_path = out_dir / f"{trig}_benchmark.pdf"
        save_bar_graph(
            labels,
            cpu_medians,
            f"CPU Time Benchmark Results for {FULL_NAME[trig]}",
            save_path,
            errors=cpu_stddevs,
        )


def generate_all_graph(
    data: dict[str, Any], trig_names: list[str], output_name: str, title: str
) -> None:
    out_dir = Path(variables.REPORT_CYCLES_DIR)
    out_dir.mkdir(parents=True, exist_ok=True)

    ordered_variants: list[str] = []
    for trig in trig_names:
        normalized_trig = normalize_trig_name(trig)
        valid_bases = [normalized_trig, f"{normalized_trig}x"]
        ordered_variants.extend(
            variant
            for variant in data.keys()
            if variant not in ordered_variants
            and any(part in valid_bases for part in variant.split("_"))
        )

    if not ordered_variants:
        return

    labels = [format_variant_label(variant) for variant in ordered_variants]
    cpu_medians = [
        data[variant].get("median", {}).get("cpu_time", 0)
        for variant in ordered_variants
    ]
    cpu_stddevs = [
        data[variant].get("stddev", {}).get("cpu_time", 0)
        for variant in ordered_variants
    ]

    save_bar_graph(
        labels, cpu_medians, title, out_dir / output_name, errors=cpu_stddevs
    )


def generate_ulp_graph(data: dict[str, list[float]], functions: list[str]) -> None:
    out_dir = Path(variables.REPORT_ULP_DIR)
    out_dir.mkdir(parents=True, exist_ok=True)

    for trig in functions:
        normalized_trig = normalize_trig_name(trig)
        valid_bases = [normalized_trig, f"{normalized_trig}x"]
        variants = [
            key
            for key in data.keys()
            if any(part in valid_bases for part in key.split("_"))
        ]

        if not variants:
            continue

        labels = [format_variant_label(variant) for variant in variants]
        ulp_medians = [median(data[variant]) for variant in variants]
        save_bar_graph(
            labels,
            ulp_medians,
            f"ULP Error Results for {FULL_NAME[trig]}",
            out_dir / f"{trig}_ulp.pdf",
            ylabel="ULP Error",
            yscale="log",
        )


def generate_all_ulp_graph(
    data: dict[str, list[float]], trig_names: list[str], output_name: str, title: str
) -> None:
    out_dir = Path(variables.REPORT_ULP_DIR)
    out_dir.mkdir(parents=True, exist_ok=True)

    ordered_variants: list[str] = []
    for trig in trig_names:
        normalized_trig = normalize_trig_name(trig)
        valid_bases = [normalized_trig, f"{normalized_trig}x"]
        ordered_variants.extend(
            variant
            for variant in data.keys()
            if variant not in ordered_variants
            and any(part in valid_bases for part in variant.split("_"))
        )

    if not ordered_variants:
        return

    labels = [format_variant_label(variant) for variant in ordered_variants]
    ulp_medians = [median(data[variant]) for variant in ordered_variants]
    save_bar_graph(
        labels,
        ulp_medians,
        title,
        out_dir / output_name,
        ylabel="ULP Error",
        yscale="log",
    )


def generate_absolute_error_graph(
    data: dict[str, list[float]], functions: list[str]
) -> None:
    out_dir = Path(variables.REPORT_ULP_DIR)
    out_dir.mkdir(parents=True, exist_ok=True)

    for trig in functions:
        normalized_trig = normalize_trig_name(trig)
        valid_bases = [normalized_trig, f"{normalized_trig}x"]
        variants = [
            key
            for key in data.keys()
            if any(part in valid_bases for part in key.split("_"))
        ]

        if not variants:
            continue

        labels = [format_variant_label(variant) for variant in variants]
        error_medians = [median(data[variant]) for variant in variants]
        save_bar_graph(
            labels,
            error_medians,
            f"Absolute Error Results for {FULL_NAME[trig]}",
            out_dir / f"{trig}_absolute_error.pdf",
            ylabel="Absolute Error",
            yscale="log",
        )


def generate_all_absolute_error_graph(
    data: dict[str, list[float]], trig_names: list[str], output_name: str, title: str
) -> None:
    out_dir = Path(variables.REPORT_ULP_DIR)
    out_dir.mkdir(parents=True, exist_ok=True)

    ordered_variants: list[str] = []
    for trig in trig_names:
        normalized_trig = normalize_trig_name(trig)
        valid_bases = [normalized_trig, f"{normalized_trig}x"]
        ordered_variants.extend(
            variant
            for variant in data.keys()
            if variant not in ordered_variants
            and any(part in valid_bases for part in variant.split("_"))
        )

    if not ordered_variants:
        return

    labels = [format_variant_label(variant) for variant in ordered_variants]
    error_medians = [median(data[variant]) for variant in ordered_variants]
    save_bar_graph(
        labels,
        error_medians,
        title,
        out_dir / output_name,
        ylabel="Absolute Error",
        yscale="log",
    )


def plot_bench():
    bench = load_file(variables.BENCH)
    data = load_data(bench, variables.TRIG_FUNCTIONS)
    generate_graph(data, ["sin", "cos", "tan"])
    generate_all_graph(
        data,
        ["sin", "cos", "tan"],
        "all_benchmark.pdf",
        "CPU Time Benchmark Results for All Double Functions",
    )

    benchf = load_file(variables.BENCHF)
    dataf = load_data(benchf, variables.TRIG_FUNCTIONS)
    generate_graph(dataf, ["sinf", "cosf", "tanf"])
    generate_all_graph(
        dataf,
        ["sinf", "cosf", "tanf"],
        "allf_benchmark.pdf",
        "CPU Time Benchmark Results for All Float Functions",
    )


def plot_ulp() -> None:
    data = load_ulp_samples(variables.TRIG_FUNCTIONS, use_float=False)
    generate_ulp_graph(data, ["sin", "cos", "tan"])
    generate_all_ulp_graph(
        data,
        ["sin", "cos", "tan"],
        "all_ulp.pdf",
        "ULP Error Results for All Double Functions",
    )

    dataf = load_ulp_samples(variables.TRIG_FUNCTIONS, use_float=True)
    generate_ulp_graph(dataf, ["sinf", "cosf", "tanf"])
    generate_all_ulp_graph(
        dataf,
        ["sinf", "cosf", "tanf"],
        "allf_ulp.pdf",
        "ULP Error Results for All Float Functions",
    )

    absolute_data = load_absolute_error_samples(
        variables.TRIG_FUNCTIONS, use_float=False
    )
    generate_absolute_error_graph(absolute_data, ["sin", "cos", "tan"])
    generate_all_absolute_error_graph(
        absolute_data,
        ["sin", "cos", "tan"],
        "all_absolute_error.pdf",
        "Absolute Error Results for All Double Functions",
    )

    absolute_dataf = load_absolute_error_samples(
        variables.TRIG_FUNCTIONS, use_float=True
    )
    generate_absolute_error_graph(absolute_dataf, ["sinf", "cosf", "tanf"])
    generate_all_absolute_error_graph(
        absolute_dataf,
        ["sinf", "cosf", "tanf"],
        "allf_absolute_error.pdf",
        "Absolute Error Results for All Float Functions",
    )
