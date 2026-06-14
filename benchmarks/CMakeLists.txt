find_program(UV_EXECUTABLE uv REQUIRED)

add_executable(benchmark_cycles benchmark_cycles.cpp)
add_executable(benchmark_cycles_float benchmark_cycles_float.cpp)
add_executable(mathx_generate_reports generate_reports.cpp)

target_link_libraries(benchmark_cycles PRIVATE benchmark::benchmark mathx mathx_warnings)
target_link_libraries(benchmark_cycles_float PRIVATE benchmark::benchmark mathx mathx_warnings)
target_link_libraries(mathx_generate_reports PRIVATE mathx mathx_warnings)

set(MATHX_REPORT_DIR "${PROJECT_SOURCE_DIR}/report")

add_test(
    NAME benchmark.mathx.sum
    COMMAND
        benchmark_cycles
        --benchmark_min_time=0.001
        --benchmark_repetitions=1
        --benchmark_report_aggregates_only=true
        --benchmark_out_format=json
        --benchmark_out=${CMAKE_CURRENT_BINARY_DIR}/mathx-benchmark.json)

add_test(
    NAME benchmark.mathx.generate_reports
    COMMAND mathx_generate_reports ${MATHX_REPORT_DIR})

add_test(
    NAME benchmark.mathx.ulp_report
    COMMAND
        ${UV_EXECUTABLE}
        run
        --script
        ${PROJECT_SOURCE_DIR}/utils/plot_benchmarks.py
        ${MATHX_REPORT_DIR}
        --output
        ${MATHX_REPORT_DIR}/ulp_report.png
        --summary
        ${MATHX_REPORT_DIR}/ulp_summary.json)

set_tests_properties(benchmark.mathx.sum PROPERTIES LABELS "benchmark")
set_tests_properties(benchmark.mathx.generate_reports PROPERTIES LABELS "report")
set_tests_properties(benchmark.mathx.ulp_report PROPERTIES LABELS "ulp")
set_tests_properties(benchmark.mathx.ulp_report PROPERTIES DEPENDS benchmark.mathx.generate_reports)
