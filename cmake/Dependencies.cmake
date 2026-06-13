include_guard(GLOBAL)

include(FetchContent)

function(mathx_suppress_external_warnings)
    foreach(target_name IN LISTS ARGN)
        if(NOT TARGET ${target_name})
            continue()
        endif()

        if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
            target_compile_options(${target_name} PRIVATE -w)
        elseif(MSVC)
            target_compile_options(${target_name} PRIVATE /W0)
        endif()
    endforeach()
endfunction()

function(mathx_fetch_googletest)
    if(TARGET GTest::gtest)
        return()
    endif()

    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP ON)
    FetchContent_MakeAvailable(googletest)

    mathx_suppress_external_warnings(gtest gtest_main gmock gmock_main)
endfunction()

function(mathx_fetch_google_benchmark)
    if(TARGET benchmark::benchmark)
        return()
    endif()

    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        googlebenchmark
        URL https://github.com/google/benchmark/archive/refs/tags/v1.9.4.zip
        DOWNLOAD_EXTRACT_TIMESTAMP ON)
    FetchContent_MakeAvailable(googlebenchmark)

    mathx_suppress_external_warnings(benchmark benchmark_main)
endfunction()
