# Binaries
BENCH = "benchmark_cycles"
BENCHF = "benchmark_cycles_float"
ULP = "precision"

# Common Directories
BENCH_DIR = "build/benchmarks/"
REPORT_CYCLES_DIR = "report/cycles"
REPORT_ULP_DIR = "report/ulp"

# Benchmarked functions
TRIG_FUNCTIONS = [
    "bench_std_sin",
    "bench_sin_horner",
    "bench_sin_estrin",
    "bench_sinx",
    "bench_std_cos",
    "bench_cos_horner",
    "bench_cos_estrin",
    "bench_cosx",
    "bench_std_tan",
    "bench_tan_horner",
    "bench_tan_estrin",
    "bench_tan_cossin_horner",
    "bench_tan_cossin_estrin",
    "bench_tanx",
]
