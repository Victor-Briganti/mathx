#ifndef MATHX_BENCHMARKS_FUNCTION_CASES_H
#define MATHX_BENCHMARKS_FUNCTION_CASES_H

#include <cstddef>
#include <random>
#include <vector>

namespace {

constexpr std::size_t N = 4096;

static std::vector<double> generate_random_vector(std::size_t size,
    double lower = -M_PI,
    double upper = M_PI)
{
    std::mt19937_64 gen(12345);
    std::uniform_real_distribution<double> dist(lower, upper);

    std::vector<double> values(size);

    for (std::size_t i = 0; i < size; ++i) {
        values[i] = dist(gen);
    }

    return values;
}

} // namespace

const std::vector<double>& input_values()
{
    static const std::vector<double> values = generate_random_vector(N);
    return values;
}

#endif // MATHX_BENCHMARKS_FUNCTION_CASES_H
