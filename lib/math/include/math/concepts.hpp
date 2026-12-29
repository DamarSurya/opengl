#pragma once
#include <type_traits>

namespace math {
template <typename T>
concept IsFloatingPoint = std::is_floating_point_v<T>;
template <typename T>
concept IsIntegral = std::is_integral_v<T>;
template <typename T>
concept ValidNumeric = IsIntegral<T> || IsFloatingPoint<T>;

} // namespace math
