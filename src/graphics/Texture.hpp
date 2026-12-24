#pragma once
#include <string>
#include <string_view>

#include "types/Types.hpp"

namespace rona {
class Texture {
public:
  std::string path;
  ui32 id{0};

  Texture() = default;
  Texture(const std::string& p_path, ui32 p_id) : path(p_path), id(p_id) {}
  Texture(const Texture&) = delete;
  auto operator=(const Texture&) = delete;
};

auto LoadTexture(std::string_view path) -> Texture;

} // namespace rona
