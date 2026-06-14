#include "transformation.h"

//==============================================================================
// PRIVATE
//==============================================================================

template <typename T>
static inline T sin_poly_horner(T x)
{
    if constexpr (std::is_same_v<T, double>) {
        static constexpr double C0 = 0x1.ffffff8948109p-1;
        static constexpr double C1 = -0x1.55552d2f867fcp-3;
        static constexpr double C2 = 0x1.110265b47f699p-7;
        static constexpr double C3 = -0x1.982671f825865p-13;

        const double x2 = x * x;
        return x * (C0 + x2 * (C1 + x2 * (C2 + x2 * C3)));
    } else {
        static constexpr float C0 = 1.0f;
        static constexpr float C1 = -0x1.55554p-3f;
        static constexpr float C2 = 0x1.1105bep-7f;
        static constexpr float C3 = -0x1.98dd16p-13f;

        const float x2 = x * x;
        return x * (C0 + x2 * (C1 + x2 * (C2 + x2 * C3)));
    }
}

template <typename T>
static inline T cos_poly_horner(T x)
{
    if constexpr (std::is_same_v<T, double>) {
        static constexpr double C0 = 0x1.ffffff131e424p-1;
        static constexpr double C1 = -0x1.ffff9fd4898bap-2;
        static constexpr double C2 = 0x1.553cec45ef9abp-5;
        static constexpr double C3 = -0x1.64257d1c55c07p-10;

        const double x2 = x * x;
        return C0 + x2 * (C1 + x2 * (C2 + x2 * C3));
    } else {
        static constexpr float C0 = 1;
        static constexpr float C1 = -0x1.55554p-3f;
        static constexpr float C2 = 0x1.1105bep-7f;
        static constexpr float C3 = -0x1.98dd16p-13f;

        const float x2 = x * x;
        return x * (C0 + x2 * (C1 + x2 * (C2 + x2 * C3)));
    }
}

template <typename T>
static inline T tan_poly_horner(T x)
{
    if constexpr (std::is_same_v<T, double>) {
        static constexpr double C0 = 0x1.00015a5f5f4f9p0;
        static constexpr double C1 = 0x1.54ae7deb63acap-2;
        static constexpr double C2 = 0x1.1c350a1c5b0c9p-3;
        static constexpr double C3 = 0x1.22b9e5005fd8fp-5;
        static constexpr double C4 = 0x1.841b36739094fp-5;

        const double x2 = x * x;
        return x * (C0 + x2 * (C1 + x2 * (C2 + x2 * (C3 + x2 * C4))));
    } else {
        static constexpr float C0 = 0x1.00015ap0f;
        static constexpr float C1 = 0x1.54ae96p-2f;
        static constexpr float C2 = 0x1.1c341cp-3f;
        static constexpr float C3 = 0x1.22c11cp-5f;
        static constexpr float C4 = 0x1.841666p-5f;

        const float x2 = x * x;
        return x * (C0 + x2 * (C1 + x2 * (C2 + x2 * (C3 + x2 * C4))));
    }
}

//==============================================================================
// PUBLIC
//==============================================================================

double sin_horner_x(const double x)
{
    double r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<double> || x < -PI_4<double>, 0)) {
        auto res = cody_waite(x);
        r = res.r;
        q = res.q;
    }

    const double s = sin_poly_horner(r);
    const double c = cos_poly_horner(r);
    return reconstruct_sin(q, s, c);
}

double cos_horner_x(const double x)
{
    double r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<double> || x < -PI_4<double>, 0)) {
        auto res = cody_waite(x);
        r = res.r;
        q = res.q;
    }

    const double s = sin_poly_horner(r);
    const double c = cos_poly_horner(r);
    return reconstruct_cos(q, s, c);
}

double tan_horner_x(const double x)
{
    double r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<double> || x < -PI_4<double>, 0)) {
        auto res = cody_waite(x);
        r = res.r;
        q = res.q;
    }

    const double p = tan_poly_horner(r);
    if (q & 1) {
        return -1.0 / p;
    }

    return p;
}

float sinf_horner_x(const float x)
{
    float r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<float> || x < -PI_4<float>, 0)) {
        auto res = cody_waite(x);
        r = res.r;
        q = res.q;
    }

    const float s = sin_poly_horner(r);
    const float c = cos_poly_horner(r);
    return reconstruct_sin(q, s, c);
}

float cosf_horner_x(const float x)
{
    float r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<float> || x < -PI_4<float>, 0)) {
        auto res = cody_waite(x);
        r = res.r;
        q = res.q;
    }

    const float s = sin_poly_horner(r);
    const float c = cos_poly_horner(r);
    return reconstruct_cos(q, s, c);
}

float tanf_horner_x(const float x)
{
    float r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<float> || x < -PI_4<float>, 0)) {
        auto res = cody_waite(x);
        r = res.r;
        q = res.q;
    }

    const float p = tan_poly_horner(r);
    if (q & 1) {
        return -1.0f / p;
    }

    return p;
}