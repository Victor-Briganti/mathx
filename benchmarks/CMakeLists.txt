find_program(UV_EXECUTABLE uv REQUIRED)

add_executable(benchmark_cycles benchmark_cycles.cpp)
add_executable(benchmark_cycles_float benchmark_cycles_float.cpp)
add_executable(precision precision.cpp)

target_link_libraries(benchmark_cycles PRIVATE benchmark::benchmark mathx mathx_warnings)
target_link_libraries(benchmark_cycles_float PRIVATE benchmark::benchmark mathx mathx_warnings)
target_link_libraries(precision PRIVATE benchmark::benchmark mathx mathx_warnings)
