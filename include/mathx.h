#ifndef MATHX_H
#define MATHX_H

#include <cmath>
#include <numbers>

//==============================================================================
// Geometric Method
//==============================================================================

template <typename T> inline T cos_geometric_x(const T x)
{
    constexpr T TP
        = static_cast<T>(1.0) / (static_cast<T>(2.0) * std::numbers::pi_v<T>);
    T y = x * TP;
    y -= static_cast<T>(0.25) + std::floor(y + static_cast<T>(0.25));
    return y * static_cast<T>(16.0) * (std::abs(y) - static_cast<T>(0.5));
}

template <typename T> inline T sin_geometric_x(const T x)
{
    constexpr T TP
        = static_cast<T>(1.0) / (static_cast<T>(2.0) * std::numbers::pi_v<T>);
    T y = x * TP;
    y -= static_cast<T>(0.5) + std::floor(y);
    return y * static_cast<T>(16.0) * (std::abs(y) - static_cast<T>(0.5));
}

template <typename T> inline T tan_geometric_x(const T x)
{
    return sin_geometric_x(x) / cos_geometric_x(x);
}

//==============================================================================
// Estrin Method
//==============================================================================

// Double version
double sin_estrin_x(const double x);
double cos_estrin_x(const double x);
double tan_estrin_x(const double x);

// Float version
float sinf_estrin_x(const float x);
float cosf_estrin_x(const float x);
float tanf_estrin_x(const float x);

//==============================================================================
// Horner Method
//==============================================================================

// Double version
double sin_horner_x(const double x);
double cos_horner_x(const double x);
double tan_horner_x(const double x);

// Float version
float sinf_horner_x(const float x);
float cosf_horner_x(const float x);
float tanf_horner_x(const float x);

#endif // MATHX_H
