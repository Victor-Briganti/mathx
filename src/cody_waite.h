#ifndef CODY_WAITE
#define CODY_WAITE

#include <cmath>

struct Reduction {
    double r;
    int q;
};

static inline double neartoint(double x)
{
    // 1.5 * 2^52
    constexpr double TO_INT = 6755399441055744.0; 

    if (__builtin_expect(std::abs(x) < TO_INT, 1)) {
        double y = x + TO_INT;
        y -= TO_INT;
        return y;
    }

    return std::nearbyint(x);
}

static inline Reduction cody_waite(double x)
{
    // 2 / pi
    constexpr double INV_PI2 = 0x1.45f306dc9c883p-1;

    // Split representation of pi / 2
    constexpr double c1 = 0x1.921fb54400000p+0;
    constexpr double c2 = 0x1.0b4611a600000p-34;
    constexpr double c3 = 0x1.3198a2e000000p-69;
    constexpr double c4 = 0x1.b839a25200000p-104;

    const double kf = neartoint(x * INV_PI2);

    double r = x - kf * c1;
    r -= kf * c2;
    r -= kf * c3;
    r -= kf * c4;

    return { .r = r, .q = static_cast<int>(kf) };
}

#endif // CODY_WAITE