#include "bench_utils.h"
#include "mathx.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <system_error>

namespace {

static inline double tan_cossin_horner(const double x)
{
    return sin_horner_x(x) / cos_horner_x(x);
}

static inline double tan_cossin_estrin(const double x)
{
    return sin_estrin_x(x) / cos_estrin_x(x);
}

static inline float tanf_cossin_horner(const float x)
{
    return sinf_horner_x(x) / cosf_horner_x(x);
}

static inline float tanf_cossin_estrin(const float x)
{
    return sinf_estrin_x(x) / cosf_estrin_x(x);
}

template <typename T> struct FunctionCase {
    const char* name;
    T (*reference)(T);
    T (*candidate)(T);
};

std::array function_cases {
    FunctionCase<double> { .name = "bench_sin_horner",
        .reference = std::sin,
        .candidate = sin_horner_x },
    FunctionCase<double> { .name = "bench_sin_estrin",
        .reference = std::sin,
        .candidate = sin_estrin_x },
    FunctionCase<double> { .name = "bench_sinx",
        .reference = std::sin,
        .candidate = sin_geometric_x },
    FunctionCase<double> { .name = "bench_cos_horner",
        .reference = std::cos,
        .candidate = cos_horner_x },
    FunctionCase<double> { .name = "bench_cos_estrin",
        .reference = std::cos,
        .candidate = cos_estrin_x },
    FunctionCase<double> { .name = "bench_cosx",
        .reference = std::cos,
        .candidate = cos_geometric_x },
    FunctionCase<double> { .name = "bench_tan_horner",
        .reference = std::tan,
        .candidate = tan_horner_x },
    FunctionCase<double> { .name = "bench_tan_estrin",
        .reference = std::tan,
        .candidate = tan_estrin_x },
    FunctionCase<double> { .name = "bench_tan_cossin_horner",
        .reference = std::tan,
        .candidate = tan_cossin_horner },
    FunctionCase<double> { .name = "bench_tan_cossin_estrin",
        .reference = std::tan,
        .candidate = tan_cossin_estrin },
    FunctionCase<double> { .name = "bench_tanx",
        .reference = std::tan,
        .candidate = tan_geometric_x },
};

std::array function_float_cases {
    FunctionCase<float> { .name = "bench_sin_horner",
        .reference = std::sin,
        .candidate = sinf_horner_x },
    FunctionCase<float> { .name = "bench_sin_estrin",
        .reference = std::sin,
        .candidate = sinf_estrin_x },
    FunctionCase<float> { .name = "bench_sinx",
        .reference = std::sin,
        .candidate = sin_geometric_x },
    FunctionCase<float> { .name = "bench_cos_horner",
        .reference = std::cos,
        .candidate = cosf_horner_x },
    FunctionCase<float> { .name = "bench_cos_estrin",
        .reference = std::cos,
        .candidate = cosf_estrin_x },
    FunctionCase<float> { .name = "bench_cosx",
        .reference = std::cos,
        .candidate = cos_geometric_x },
    FunctionCase<float> { .name = "bench_tan_horner",
        .reference = std::tan,
        .candidate = tanf_horner_x },
    FunctionCase<float> { .name = "bench_tan_estrin",
        .reference = std::tan,
        .candidate = tanf_estrin_x },
    FunctionCase<float> { .name = "bench_tan_cossin_horner",
        .reference = std::tan,
        .candidate = tanf_cossin_horner },
    FunctionCase<float> { .name = "bench_tan_cossin_estrin",
        .reference = std::tan,
        .candidate = tanf_cossin_estrin },
    FunctionCase<float> { .name = "bench_tanx",
        .reference = std::tan,
        .candidate = tan_geometric_x },
};

int generate_reports(const std::filesystem::path& output_dir)
{
    std::error_code error;
    std::filesystem::create_directories(output_dir, error);
    if (error) {
        std::cerr << "failed to create report directory '"
                  << output_dir.string() << "': " << error.message() << '\n';
        return 1;
    }

    for (const auto& func : function_cases) {
        const auto output_path = output_dir / (std::string(func.name) + ".csv");
        std::ofstream output(output_path);
        if (!output) {
            std::cerr << "failed to open report file '" << output_path.string()
                      << "'\n";
            return 1;
        }

        output << "x,reference,candidate\n";
        output << std::setprecision(17);

        for (const double x : input_values<double>()) {
            output << x << ',' << func.reference(x) << ',' << func.candidate(x)
                   << '\n';
        }
    }

    for (const auto& func : function_float_cases) {
        const auto output_path
            = output_dir / (std::string(func.name) + "_float" + ".csv");
        std::ofstream output(output_path);
        if (!output) {
            std::cerr << "failed to open report file '" << output_path.string()
                      << "'\n";
            return 1;
        }

        output << "x,reference,candidate\n";
        output << std::setprecision(17);

        for (const float x : input_values<float>()) {
            output << x << ',' << func.reference(x) << ',' << func.candidate(x)
                   << '\n';
        }
    }

    return 0;
}

} // namespace

int main(int argc, char** argv)
{
    if (argc > 2) {
        std::cerr << "usage: " << argv[0] << " [output_dir]\n";
        return 1;
    }

    const auto output_dir = argc == 2 ? std::filesystem::path(argv[1])
                                      : std::filesystem::path("report/ulp");
    return generate_reports(output_dir);
}
