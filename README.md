# mathx

Minimal C++ project scaffold with CMake, GoogleTest, Google Benchmark, CTest integration, clang-format, clang-tidy, uv-based Python utilities, and GitHub Actions.

## Layout

- `src/`: production sources
- `tests/`: unit tests
- `benchmarks/`: benchmark sources
- `utils/`: helper scripts
- `cmake/`: shared CMake modules

## Requirements

- CMake 3.31+
- Ninja
- Clang or GCC
- Python 3
- `uv`

## Configure and build

```sh
cmake --preset debug
cmake --preset release
cmake --build build
```

## Run with CTest

Run everything configured in a preset:

```sh
ctest --preset debug-all
ctest --preset release-all
```

Run only unit tests:

```sh
ctest --preset debug-tests
ctest --preset release-tests
```

Run only benchmarks:

```sh
ctest --preset debug-benchmarks
ctest --preset release-benchmarks
```

You can also use labels directly:

```sh
ctest --test-dir build/debug -L test --output-on-failure
ctest --test-dir build/debug -L benchmark --output-on-failure
```

## Formatting and static analysis

```sh
clang-format -i src/*.cpp src/*.h tests/*.cpp benchmarks/*.cpp
clang-tidy -p build/debug src/mathx.cpp tests/mathx_tests.cpp benchmarks/mathx_benchmarks.cpp
```

## Benchmark utilities

Export benchmark results:

```sh
build/benchmarks/mathx_benchmarks --output benchmark-results.json
```

Generate a graph:

```sh
uv run utils/plot_benchmarks.py benchmark-results.json --output benchmark-results.png
```
