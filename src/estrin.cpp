#include "transformation.h"

//==============================================================================
// PRIVATE
//==============================================================================

template <typename T>
static inline T sin_poly_estrin(const T x)
{
    using Traits = SinPolyTraits<T>;

    const T x2 = x * x;
    const T x4 = x2 * x2;

    const T t0 = Traits::C0 + Traits::C1 * x2;
    const T t1 = Traits::C2 + Traits::C3 * x2;

    return x * (t0 + t1 * x4);
}

template <typename T>
static inline T cos_poly_estrin(const T x)
{
    using Traits = CosPolyTraits<T>;

    const T x2 = x * x;
    const T x4 = x2 * x2;

    const T t0 = Traits::C0 + Traits::C1 * x2;
    const T t1 = Traits::C2 + Traits::C3 * x2;

    return t0 + t1 * x4;
}

template <typename T>
static inline T tan_poly_estrin(const T x)
{
    using Traits = TanPolyTraits<T>;

    const T x2 = x * x;
    const T x4 = x2 * x2;
    const T x8 = x4 * x4;

    const T t0 = Traits::C0 + Traits::C1 * x2;
    const T t1 = Traits::C2 + Traits::C3 * x2;
    const T t3 = Traits::C4 * x8;
    const T t4 = t0 + t1 * x4;

    return x * (t3 + t4);
}

//==============================================================================
// PUBLIC
//==============================================================================

double sin_estrin_x(const double x)
{
    double r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<double> || x < -PI_4<double>, 0)) {
        auto res = cody_waite<double>(x);
        r = res.r;
        q = res.q;
    }

    const double s = sin_poly_estrin(r);
    const double c = cos_poly_estrin(r);
    return reconstruct_sin(q, s, c);
}

double cos_estrin_x(const double x)
{
    double r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<double> || x < -PI_4<double>, 0)) {
        auto res = cody_waite<double>(x);
        r = res.r;
        q = res.q;
    }

    const double s = sin_poly_estrin(r);
    const double c = cos_poly_estrin(r);
    return reconstruct_cos(q, s, c);
}

double tan_estrin_x(const double x)
{
    double r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<double> || x < -PI_4<double>, 0)) {
        auto res = cody_waite<double>(x);
        r = res.r;
        q = res.q;
    }

    const double p = tan_poly_estrin(r);
    if (q & 1) {
        return -1.0 / p;
    }

    return p;
}

float sinf_estrin_x(const float x)
{
    float r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<float> || x < -PI_4<float>, 0)) {
        auto res = cody_waite<float>(x);
        r = res.r;
        q = res.q;
    }

    const float s = sin_poly_estrin(r);
    const float c = cos_poly_estrin(r);
    return reconstruct_sin(q, s, c);
}

float cosf_estrin_x(const float x)
{
    float r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<float> || x < -PI_4<float>, 0)) {
        auto res = cody_waite<float>(x);
        r = res.r;
        q = res.q;
    }

    const float s = sin_poly_estrin(r);
    const float c = cos_poly_estrin(r);
    return reconstruct_cos(q, s, c);
}

float tanf_estrin_x(const float x)
{
    float r = x;
    int q = 0;
    if (__builtin_expect(x > PI_4<float> || x < -PI_4<float>, 0)) {
        auto res = cody_waite<float>(x);
        r = res.r;
        q = res.q;
    }

    const float p = tan_poly_estrin(r);
    if (q & 1) {
        return -1.0f / p;
    }

    return p;
}
