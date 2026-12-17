#pragma once
#include <type_traits>

namespace rona {
template <typename T>
  requires std::is_arithmetic_v<T>
class ID_Type {
public:
  T value{};
  
  constexpr ID_Type() = default;
  constexpr explicit ID_Type(const T& v) : value(v) {}
};




}
