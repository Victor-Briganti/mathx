#include "bench_utils.h"
#include "mathx.h"

#include <benchmark/benchmark.h>

#include <cmath>
#include <cstdint>
#include <vector>

static void bench_std_sin(benchmark::State& state)
{
    const auto& values = input_values<double>();

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += std::sin(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_std_sin);

static void bench_sin_horner(benchmark::State& state)
{
    const auto& values = input_values<double>();

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += sin_horner_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_sin_horner);

static void bench_sin_estrin(benchmark::State& state)
{
    const auto& values = input_values<double>();

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += sin_estrin_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_sin_estrin);

static void bench_sinx(benchmark::State& state)
{
    const auto& values = input_values<double>();

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += sin_geometric_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_sinx);

static void bench_std_cos(benchmark::State& state)
{
    double pi = std::numbers::pi_v<double>;
    const auto& values = input_values<double>(0.0, 2 * pi);

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += std::cos(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_std_cos);

static void bench_cos_horner(benchmark::State& state)
{
    double pi = std::numbers::pi_v<double>;
    const auto& values = input_values<double>(0.0, 2 * pi);

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += cos_horner_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_cos_horner);

static void bench_cos_estrin(benchmark::State& state)
{
    double pi = std::numbers::pi_v<double>;
    const auto& values = input_values<double>(0.0, 2 * pi);

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += cos_estrin_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_cos_estrin);

static void bench_cosx(benchmark::State& state)
{
    double pi = std::numbers::pi_v<double>;
    const auto& values = input_values<double>(0.0, 2 * pi);

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += cos_geometric_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_cosx);

static void bench_std_tan(benchmark::State& state)
{
    const auto& values = input_values<double>();

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += std::tan(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_std_tan);

static void bench_tan_horner(benchmark::State& state)
{
    const auto& values = input_values<double>();

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += tan_horner_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_tan_horner);

static void bench_tan_estrin(benchmark::State& state)
{
    const auto& values = input_values<double>();

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += tan_estrin_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_tan_estrin);

static void bench_tan_cossin_horner(benchmark::State& state)
{
    const auto& values = input_values<double>();

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += sin_horner_x(x) / cos_horner_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_tan_cossin_horner);

static void bench_tan_cossin_estrin(benchmark::State& state)
{
    const auto& values = input_values<double>();

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += sin_estrin_x(x) / cos_estrin_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_tan_cossin_estrin);

static void bench_tanx(benchmark::State& state)
{
    const auto& values = input_values<double>();

    for (auto _ : state) {
        double acc = 0.0;

        for (double x : values) {
            acc += tan_geometric_x(x);
        }

        benchmark::DoNotOptimize(acc);
    }

    auto it = static_cast<int64_t>(state.iterations());
    auto sz = static_cast<int64_t>(values.size());
    state.SetItemsProcessed(it * sz);
}
BENCHMARK(bench_tanx);

BENCHMARK_MAIN();
