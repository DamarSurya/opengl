#pragma once
#include "resource/ResourceInterface.hpp"
#include "types/Types.hpp"

#include <string_view>

namespace rona {
class Texture : public ResourceInterface {
public:
  ui32 id{};
    
  Texture() = default;
  Texture(ui32 p_id) : id(p_id) {}
  ~Texture();

  auto Delete() -> void;
  Texture(Texture&& rhs);
  auto operator=(Texture&& rhs) -> Texture&;
  Texture(const Texture& rhs) = delete;
  auto operator=(const Texture& rhs) -> Texture& = delete;
};

auto LoadTexture(std::string_view path, bool flip_vertically) -> Texture;

} // namespace rona
