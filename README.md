# MathX

MathX is a performance-oriented math library focused on fast approximate implementations of mathematical functions.
The library focus on sacrificing numerical accuracy to prioritize execution speed.

Currently, MathX provides implementations of trigonometric functions using two main strategies:

- **Polynomial approximations**
- **Geometric approximations**

The project is intended for scenarios where full standard-library precision is not always required and a controlled loss of accuracy can be acceptable in exchange for faster execution.

---

## Building

MathX uses CMake as its build system.

The main external dependency is [Google Benchmark](https://github.com/google/benchmark), which is used to evaluate the performance of the implemented functions.

To build the project, run:

```sh
cmake --preset release # or cmake --preset debug
cmake --build build
```

## Polynomial Generation

The implementations that rely on polynomial approximation use the [Sollya](https://www.sollya.org/) to generate them.
The scripts with the polynomials are located at `utils/sollya`.
These scripts are used to generate or adjust the polynomial coefficients used by the library.