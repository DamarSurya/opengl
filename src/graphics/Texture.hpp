#pragma once
#include <string_view>
#include "resource/ResourceHandle.hpp"
#include "resource/ResourceInterface.hpp"
#include "types/Types.hpp"

#include "glad/glad.h"

namespace rona {

enum class TextureTarget {
  TEXTURE_1D,
  TEXTURE_2D,
  TEXTURE_3D,
  TEXTURE_CUBE_MAP,
};
enum class TextureParameter {
  TEXTURE_MIN_FILTER,
  TEXTURE_MAG_FILTER,
  TEXTURE_MIN_LOD,
  TEXTURE_MAX_LOD,
  TEXTURE_BASE_LEVEL,
  TEXTURE_MAX_LEVEL,
  TEXTURE_WRAP_S,
  TEXTURE_WRAP_T,
  TEXTURE_WRAP_R,
  TEXTURE_PRIORITY,
};

enum class TextureFilter {
  LINEAR,
  NEAREST,
  LINEAR_MIPMAP_LINEAR,
  NEAREST_MIPMAP_NEAREST,
  NEAREST_MIPMAP_LINEAR,
  LINEAR_MIPMAP_NEAREST,
};
enum class TextureWrap {
  REPEAT,
  CLAMP_TO_EDGE,
  CLAMP_TO_BORDER,
};

class Texture : public ResourceInterface {
public:
  ui32 id{};
  TextureTarget target;

  Texture() = default;
  Texture(ui32 p_id) : id(p_id) {}
  ~Texture();

  auto Delete() -> void;
  auto TexImage1D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLint border, GLenum format, GLenum type, const void *pixels) -> void;
  auto TexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels) -> void;
  auto SetParameter(TextureParameter param, TextureFilter filter) -> void;
  auto SetParameter(TextureParameter param, TextureWrap filter) -> void;

  auto Bind() const noexcept -> void;
  auto UnBind() const noexcept -> void;

  Texture(Texture&& rhs);
  auto operator=(Texture&& rhs) -> Texture&;
  Texture(const Texture& rhs) = delete;
  auto operator=(const Texture& rhs) -> Texture& = delete;
};
using TextureHandle = ResourceHandle<Texture>;

auto LoadTexture(std::string_view path, bool flip_vertically) -> Texture;

} // namespace rona
