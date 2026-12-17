#pragma once
#include <type_traits>

namespace rona {
template <typename T, typename Tag>
  requires std::is_arithmetic_v<T>
class ID_Type {
public:
  using Type = T;
  T value{};
  
  constexpr ID_Type() = default;
  constexpr explicit ID_Type(const T& v) : value(v) {}
};




}
