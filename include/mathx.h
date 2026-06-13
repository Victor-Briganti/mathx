#ifndef MATHX_H
#define MATHX_H

#include <cmath>

//==============================================================================
// Geometric Method
//==============================================================================

inline double cos_geometric_x(const double x)
{
    constexpr double tp = 1.0 / (2.0 * M_PI);
    double y = x * tp;
    y -= 0.25 + std::floor(y + 0.25);
    return y * 16.0 * (std::abs(y) - 0.5);
}

inline double sin_geometric_x(const double x)
{
    constexpr double tp = 1.0 / (2.0 * M_PI);
    double y = x * tp;
    y -= 0.5 + std::floor(y);
    return y * 16.0 * (std::abs(y) - 0.5);
}

inline double tan_geometric_x(const double x)
{
    return sin_geometric_x(x) / cos_geometric_x(x);
}

//==============================================================================
// Estrin Method
//==============================================================================

double sin_estrin_x(const double x);
double cos_estrin_x(const double x);
double tan_estrin_x(const double x);

//==============================================================================
// Horner Method
//==============================================================================

double sin_horner_x(const double x);
double cos_horner_x(const double x);
double tan_horner_x(const double x);

#endif // MATHX_H