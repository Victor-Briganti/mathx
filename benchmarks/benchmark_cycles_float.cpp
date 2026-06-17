#include "bench_utils.h"
#include "mathx.h"

#include <benchmark/benchmark.h>

#include <cmath>
#include <cstdint>
#include <vector>

static void bench_std_sin(benchmark::State& state)
{
    const auto& values = input_values<float>();

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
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
    const auto& values = input_values<float>();

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
            acc += sinf_horner_x(x);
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
    const auto& values = input_values<float>();

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
            acc += sinf_estrin_x(x);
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
    const auto& values = input_values<float>();

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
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
    float pi = std::numbers::pi_v<float>;
    const auto& values = input_values<float>(0.0, 2 * pi);

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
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
    float pi = std::numbers::pi_v<float>;
    const auto& values = input_values<float>(0.0, 2 * pi);

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
            acc += cosf_horner_x(x);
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
    float pi = std::numbers::pi_v<float>;
    const auto& values = input_values<float>(0.0, 2 * pi);

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
            acc += cosf_estrin_x(x);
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
    float pi = std::numbers::pi_v<float>;
    const auto& values = input_values<float>(0.0, 2 * pi);

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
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
    const auto& values = input_values<float>();

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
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
    const auto& values = input_values<float>();

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
            acc += tanf_horner_x(x);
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
    const auto& values = input_values<float>();

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
            acc += tanf_estrin_x(x);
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
    const auto& values = input_values<float>();

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
            acc += sinf_horner_x(x) / cosf_horner_x(x);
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
    const auto& values = input_values<float>();

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
            acc += sinf_estrin_x(x) / cosf_estrin_x(x);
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
    const auto& values = input_values<float>();

    for (auto _ : state) {
        float acc = 0.0;

        for (float x : values) {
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
