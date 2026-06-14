#ifndef CODY_WAITE
#define CODY_WAITE

#include <cmath>
#include <type_traits>

//==============================================================================
// Constants
//==============================================================================

template <typename T>
constexpr T PI_4;

template <>
inline constexpr double PI_4<double> = 0x1.921fb54442d18p-1;

template <>
inline constexpr float PI_4<float> = 0x1.921fb4p-1f;

template <typename T>
struct SinPolyTraits;

template <>
struct SinPolyTraits<double> {
    static constexpr double C0 = 0x1.ffffff8948109p-1;
    static constexpr double C1 = -0x1.55552d2f867fcp-3;
    static constexpr double C2 = 0x1.110265b47f699p-7;
    static constexpr double C3 = -0x1.982671f825865p-13;
};

template <>
struct SinPolyTraits<float> {
    static constexpr float C0 = 1.0f;
    static constexpr float C1 = -0x1.55554p-3f;
    static constexpr float C2 = 0x1.1105bep-7f;
    static constexpr float C3 = -0x1.98dd16p-13f;
};

template <typename T>
struct CosPolyTraits;

template <>
struct CosPolyTraits<double> {
    static constexpr double C0 = 0x1.ffffff131e424p-1;
    static constexpr double C1 = -0x1.ffff9fd4898bap-2;
    static constexpr double C2 = 0x1.553cec45ef9abp-5;
    static constexpr double C3 = -0x1.64257d1c55c07p-10;
};

template <>
struct CosPolyTraits<float> {
    static constexpr float C0 = 1.0f;
    static constexpr float C1 = -0x1.55554p-3f;
    static constexpr float C2 = 0x1.1105bep-7f;
    static constexpr float C3 = -0x1.98dd16p-13f;
};

template <typename T>
struct TanPolyTraits;

template <>
struct TanPolyTraits<double> {
    static constexpr double C0 = 0x1.00015a5f5f4f9p0;
    static constexpr double C1 = 0x1.54ae7deb63acap-2;
    static constexpr double C2 = 0x1.1c350a1c5b0c9p-3;
    static constexpr double C3 = 0x1.22b9e5005fd8fp-5;
    static constexpr double C4 = 0x1.841b36739094fp-5;
};

template <>
struct TanPolyTraits<float> {
    static constexpr float C0 = 0x1.00015ap0f;
    static constexpr float C1 = 0x1.54ae96p-2f;
    static constexpr float C2 = 0x1.1c341cp-3f;
    static constexpr float C3 = 0x1.22c11cp-5f;
    static constexpr float C4 = 0x1.841666p-5f;
};

//==============================================================================
// Reduction and Reconstruction
//==============================================================================

template <typename T>
struct Reduction {
    T r;
    int q;
};

template <typename T>
static inline T neartoint(T x)
{
    constexpr T TO_INT = []() {
        if constexpr (std::is_same_v<T, double>) {
            // 1.5 * 2^52
            return 0x1.8p52;
        } else {
            // 1.5 * 2^23
            return 0x1.8p23f;
        }
    }();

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
    constexpr T INV_PI2 = []() {
        if constexpr (std::is_same_v<T, double>) {
            return 0x1.45f306dc9c883p-1;
        } else {
            return 0x1.45f306dcp-1f;
        }
    }();

    // Split representation of pi / 2
    constexpr T C1 = static_cast<T>(0x1.921fb54400000p+0);
    constexpr T C2 = static_cast<T>(0x1.0b4611a600000p-34);
    constexpr T C3 = static_cast<T>(0x1.3198a2e000000p-69);
    constexpr T C4 = static_cast<T>(0x1.b839a25200000p-104);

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
