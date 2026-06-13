#include "mathx.h"

namespace mathx {

int sum(std::span<const int> values) noexcept
{
    int total = 0;
    for (const int value : values)
        total += value;

    return total;
}

}
