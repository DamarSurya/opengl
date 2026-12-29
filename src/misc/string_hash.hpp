#pragma once
#include "types/Types.hpp"

#include "xxhash.h"
#include <string_view>

namespace rona {
inline auto StringHash64(std::string_view str) noexcept -> ui64 {
  return static_cast<ui64>(XXH3_64bits(static_cast<const void*>(str.data()), str.length()));
}

} // namespace rona
