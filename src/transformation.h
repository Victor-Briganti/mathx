#ifndef CODY_WAITE
#define CODY_WAITE

#include <cmath>
#include <type_traits>

template <typename T>
constexpr T PI_4 = std::is_same_v<T, double> ? 0x1.921fb54442d18p-1 : 0x1.921fb4p-1f;

template <typename T>
struct Reduction {
    T r;
    int q;
};

template <typename T>
static inline T neartoint(T x)
{
    // 1.5 * 2^52 or 1.5 * 2^23
    constexpr T TO_INT = std::is_same_v<T, double> ? 0x1.8p52 : 0x1.8p23;

    if (__builtin_expect(std::abs(x) < TO_INT, 1)) {
        T y = x + TO_INT;
        y -= TO_INT;
        return y;
    }

    return std::nearbyint(x);
}

template <typename T>
static inline Reduction<T> cody_waite(const T x)
{
    // 2 / pi
    constexpr T INV_PI2 = std::is_same_v<T, double> ? 0x1.45f306dc9c883p-1 : 0x1.45f306dcp-1;

    // Split representation of pi / 2
    constexpr T C1 = T(0x1.921fb54400000p+0);
    constexpr T C2 = T(0x1.0b4611a600000p-34);
    constexpr T C3 = T(0x1.3198a2e000000p-69);
    constexpr T C4 = T(0x1.b839a25200000p-104);

    const T kf = neartoint(x * INV_PI2);

    T r = x - kf * C1;
    r -= kf * C2;
    r -= kf * C3;
    r -= kf * C4;

    return { .r = r, .q = static_cast<int>(kf) };
}

template <typename T>
static inline T reconstruct_sin(const int q, const T s, const T c)
{
    const int n = q & 3;
    const T sign = 1 - 2 * static_cast<T>((n >> 1) & 1);
    return sign * (s + static_cast<T>(n & 1) * (c - s));
}

template <typename T>
static inline T reconstruct_cos(const int q, const T s, const T c)
{
    return reconstruct_sin(q + 1, s, c);
}

#endif // CODY_WAITE