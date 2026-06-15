import math
from csv import DictReader
from pathlib import Path
from statistics import stdev

import script.variables as variables


def load_file(bench: str) -> list[dict[str, float]]:
    path = Path(f"{variables.REPORT_ULP_DIR}/{bench}.csv")

    with open(path, "r", encoding="utf-8") as file:
        reader = DictReader(file)
        return [
            {
                "reference": float(row["reference"]),
                "candidate": float(row["candidate"]),
            }
            for row in reader
        ]


def calculate_ulp_error(reference: float, candidate: float) -> float:
    ulp = math.ulp(reference)
    if ulp == 0.0:
        ulp = math.ulp(1.0)

    return abs(candidate - reference) / ulp


def calculate_absolute_error(reference: float, candidate: float) -> float:
    return abs(candidate - reference)


def load_error_samples(
    function_list: list[str],
    use_float: bool,
    error_fn,
) -> dict[str, list[float]]:
    results: dict[str, list[float]] = {}

    for func in function_list:
        if "std" in func:
            continue

        file_name = f"{func}_float" if use_float else func
        rows = load_file(file_name)
        results[file_name.removeprefix("bench_")] = [
            error_fn(row["reference"], row["candidate"]) for row in rows
        ]

    return results


def load_ulp_samples(
    function_list: list[str], use_float: bool
) -> dict[str, list[float]]:
    return load_error_samples(function_list, use_float, calculate_ulp_error)


def load_absolute_error_samples(
    function_list: list[str], use_float: bool
) -> dict[str, list[float]]:
    return load_error_samples(function_list, use_float, calculate_absolute_error)


def calculate_precision():
    results: dict[str, dict[str, float | list[float]]] = {}

    for use_float in (False, True):
        samples = load_ulp_samples(variables.TRIG_FUNCTIONS, use_float)
        for name, values in samples.items():
            results[name] = {
                "samples": values,
                "stddev": stdev(values) if len(values) > 1 else 0.0,
            }

    return results
