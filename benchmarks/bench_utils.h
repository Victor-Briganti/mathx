#ifndef MATHX_BENCHMARKS_FUNCTION_CASES_H
#define MATHX_BENCHMARKS_FUNCTION_CASES_H

#include <cstddef>
#include <numbers>
#include <random>
#include <vector>

namespace {

constexpr std::size_t N = 4096;

template <typename T>
static std::vector<T> generate_random_vector(std::size_t size,
    T lower = -std::numbers::pi_v<T>, T upper = std::numbers::pi_v<T>)
{
    std::mt19937_64 gen(12345);
    std::uniform_real_distribution<T> dist(lower, upper);

    std::vector<T> values(size);

    for (std::size_t i = 0; i < size; ++i) {
        values[i] = dist(gen);
    }

    return values;
}

} // namespace

template <typename T>
const std::vector<T>& input_values(
    T lower = -std::numbers::pi_v<T>, T upper = std::numbers::pi_v<T>)
{
    static const std::vector<T> values
        = generate_random_vector<T>(N, lower, upper);
    return values;
}

#endif // MATHX_BENCHMARKS_FUNCTION_CASES_H
