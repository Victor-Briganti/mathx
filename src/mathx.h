#pragma once

#include <span>

namespace mathx {

[[nodiscard]] int sum(std::span<const int> values) noexcept;

}
