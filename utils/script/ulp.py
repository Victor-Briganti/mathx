import math
import struct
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


def float_to_uint32(value: float) -> int:
    return struct.unpack(">I", struct.pack(">f", value))[0]


def double_to_uint64(value: float) -> int:
    return struct.unpack(">Q", struct.pack(">d", value))[0]


def calculate_ulp_error(reference: float, candidate: float, use_float: bool) -> int:
    if math.copysign(1.0, reference) != math.copysign(1.0, candidate):
        return (
            calculate_ulp_error(0.0, abs(reference), use_float)
            + calculate_ulp_error(0.0, abs(candidate), use_float)
            + 1
        )

    if use_float:
        reference_bits = float_to_uint32(reference)
        candidate_bits = float_to_uint32(candidate)
    else:
        reference_bits = double_to_uint64(reference)
        candidate_bits = double_to_uint64(candidate)

    return abs(reference_bits - candidate_bits)


def calculate_absolute_error(reference: float, candidate: float) -> float:
    return abs(candidate - reference)


def calculate_relative_error(reference: float, candidate: float) -> float:
    scale = max(abs(reference), abs(candidate))
    if scale == 0.0:
        return 0.0

    return abs(candidate - reference) / scale


def load_error_samples(
    function_list: list[str],
    use_float: bool,
    error_fn,
) -> dict[str, list[int | float]]:
    results: dict[str, list[int | float]] = {}

    for func in function_list:
        if "std" in func:
            continue

        file_name = f"{func}_float" if use_float else func
        rows = load_file(file_name)
        results[file_name.removeprefix("bench_")] = [
            error_fn(row["reference"], row["candidate"], use_float)
            if error_fn is calculate_ulp_error
            else error_fn(row["reference"], row["candidate"])
            for row in rows
        ]

    return results


def load_ulp_samples(
    function_list: list[str], use_float: bool
) -> dict[str, list[int]]:
    return load_error_samples(function_list, use_float, calculate_ulp_error)


def load_absolute_error_samples(
    function_list: list[str], use_float: bool
) -> dict[str, list[float]]:
    return load_error_samples(function_list, use_float, calculate_absolute_error)


def load_relative_error_samples(
    function_list: list[str], use_float: bool
) -> dict[str, list[float]]:
    return load_error_samples(function_list, use_float, calculate_relative_error)


def calculate_precision():
    results: dict[str, dict[str, float | list[int]]] = {}

    for use_float in (False, True):
        samples = load_ulp_samples(variables.TRIG_FUNCTIONS, use_float)
        for name, values in samples.items():
            results[name] = {
                "samples": values,
                "stddev": stdev(values) if len(values) > 1 else 0.0,
            }

    return results
