add_executable(mathx_benchmarks mathx_benchmarks.cpp)

target_link_libraries(mathx_benchmarks PRIVATE benchmark::benchmark mathx mathx_warnings)

add_test(
    NAME benchmark.mathx.sum
    COMMAND
        mathx_benchmarks
        --benchmark_min_time=0.001
        --benchmark_repetitions=1
        --benchmark_report_aggregates_only=true
        --benchmark_out_format=json
        --benchmark_out=${CMAKE_CURRENT_BINARY_DIR}/mathx-benchmark.json)

set_tests_properties(benchmark.mathx.sum PROPERTIES LABELS "benchmark")
