#include "transformation.h"

//==============================================================================
// PRIVATE
//==============================================================================

template <typename T> static inline T sin_poly_horner(T x)
{
    using Traits = SinPolyTraits<T>;

    const T x2 = x * x;
    return x
        * (Traits::C0
            + x2 * (Traits::C1 + x2 * (Traits::C2 + x2 * Traits::C3)));
}

template <typename T> static inline T cos_poly_horner(T x)
{
    using Traits = CosPolyTraits<T>;

    const T x2 = x * x;
    return Traits::C0 + x2 * (Traits::C1 + x2 * (Traits::C2 + x2 * Traits::C3));
}

template <typename T> static inline T tan_poly_horner(T x)
{
    using Traits = TanPolyTraits<T>;

    const T x2 = x * x;
    return x
        * (Traits::C0
            + x2
                * (Traits::C1
                    + x2 * (Traits::C2 + x2 * (Traits::C3 + x2 * Traits::C4))));
}

//==============================================================================
// PUBLIC
//==============================================================================

double sin_horner_x(const double x)
{
    double r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<double> || x < -PI_4<double>, 0)) {
        auto res = cody_waite<double>(x);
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
        auto res = cody_waite<double>(x);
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
        auto res = cody_waite<double>(x);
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
        auto res = cody_waite<float>(x);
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
        auto res = cody_waite<float>(x);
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
        auto res = cody_waite<float>(x);
        r = res.r;
        q = res.q;
    }

    const float p = tan_poly_horner(r);
    if (q & 1) {
        return -1.0f / p;
    }

    return p;
}
