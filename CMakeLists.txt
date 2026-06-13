cmake_minimum_required(VERSION 3.31)

project(
    mathx
    VERSION 0.1.0
    DESCRIPTION "C++ project scaffold with tests and benchmarks"
    LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

option(MATHX_BUILD_TESTS "Build unit tests" ON)
option(MATHX_BUILD_BENCHMARKS "Build benchmarks" ON)
option(MATHX_ENABLE_WARNINGS "Enable compiler warnings" ON)
option(MATHX_ENABLE_IPO "Enable interprocedural optimization when supported" ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)
include(CheckIPOSupported)
include(ProjectOptions)
include(Dependencies)

mathx_configure_global_options()

if(MATHX_ENABLE_IPO)
    check_ipo_supported(RESULT mathx_ipo_supported OUTPUT mathx_ipo_output)
    if(mathx_ipo_supported)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
    else()
        message(STATUS "IPO disabled: ${mathx_ipo_output}")
    endif()
endif()

add_subdirectory(src)

if(BUILD_TESTING AND MATHX_BUILD_TESTS)
    mathx_fetch_googletest()
    add_subdirectory(tests)
endif()

if(BUILD_TESTING AND MATHX_BUILD_BENCHMARKS)
    mathx_fetch_google_benchmark()
    add_subdirectory(benchmarks)
endif()
