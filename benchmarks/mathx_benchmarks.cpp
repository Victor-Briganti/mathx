#include "mathx.h"

#include <benchmark/benchmark.h>

#include <vector>

static void benchmark_sum(benchmark::State& state)
{
    const auto size = static_cast<std::size_t>(state.range(0));
    std::vector<int> values(size, 1);

    for (auto _ : state) {
        benchmark::DoNotOptimize(mathx::sum(values));
    }

    state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(size));
}

BENCHMARK(benchmark_sum)->Arg(64)->Arg(1024)->Arg(16384);

BENCHMARK_MAIN();
