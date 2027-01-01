#include "Texture.hpp"
#include "glad/glad.h"

#include <filesystem>
#include <utility>

#include "error/Exception.hpp"
#include "logger/Logger.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

namespace rona {
static auto TranslateTextureTarget(TextureTarget value) noexcept -> GLenum;
static auto TranslateTextureParameter(TextureParameter value) noexcept -> GLenum;
static auto TranslateTextureFilter(TextureFilter value) noexcept -> GLenum;
static auto TranslateTextureWrap(TextureWrap value) noexcept -> GLenum;

Texture::~Texture() {
  Delete();
}
auto Texture::Delete() -> void {
  if (id == 0)
    return;
  Logger::Debug("Texture::Delete(): Deleting texture. id: {}.", id);
  glDeleteTextures(1, &id);
}
auto Texture::TexImage1D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLint border, GLenum format, GLenum type, const void *pixels) -> void {
  glTexImage1D(target, level, internalformat, width, border, format, type, pixels);
}
auto Texture::TexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels) -> void {
  glTexImage2D(target, level, internalformat, width, height, border, format, type, pixels);
}
auto Texture::SetParameter(TextureParameter param, TextureFilter filter) -> void {
  auto trans_target = TranslateTextureTarget(target);
  auto trans_param = TranslateTextureParameter(param);
  auto trans_filter = TranslateTextureFilter(filter);
  glTexParameteri(trans_target, trans_param, trans_filter);
}
auto Texture::SetParameter(TextureParameter param, TextureWrap wrap) -> void {
  auto trans_target = TranslateTextureTarget(target);
  auto trans_param = TranslateTextureParameter(param);
  auto trans_wrap = TranslateTextureWrap(wrap);
  glTexParameteri(trans_target, trans_param, trans_wrap);
}
auto Texture::Bind() const noexcept -> void {
  glBindTexture(TranslateTextureTarget(target), id);
}
auto Texture::UnBind() const noexcept -> void {
  glBindTexture(TranslateTextureTarget(target), 0);
}


Texture::Texture(Texture&& rhs) {
  Delete();
  id = std::exchange(rhs.id, 0);
}
auto Texture::operator=(Texture&& rhs) -> Texture& {
  Delete();
  id = std::exchange(rhs.id, 0);
  return *this;
}

auto LoadTexture(std::string_view path, bool flip_vertically) -> Texture {
  Logger::Debug("LoadTexture(): Loading texture from {}.", path);
  if (!std::filesystem::exists(path))
    throw Exception("LoadTexture(): Texture path does not exist. Path: {}.", path);
  stbi_set_flip_vertically_on_load(flip_vertically);

  int width, height, n_channel;
  unsigned char* bytes = stbi_load(path.data(), &width, &height, &n_channel, 0);
  if (!bytes) {
    throw Exception("{}", stbi_failure_reason());
  }

  ui32 id{};
  GLenum internalFormat{};

  switch (n_channel) {
  case 1:
    internalFormat = GL_RED;
    break;
  case 2:
    internalFormat = GL_RG;
    break;
  case 3:
    internalFormat = GL_RGB;
    break;
  case 4:
    internalFormat = GL_RGBA;
    break;
  default:
    internalFormat = GL_RGB;
  }

  glGenTextures(1, &id);
  glBindTexture(GL_TEXTURE_2D, id);

  glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, internalFormat, GL_UNSIGNED_BYTE, bytes);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

  glBindTexture(GL_TEXTURE_2D, 0);

  stbi_set_flip_vertically_on_load(false);
  return Texture(id);
}

static auto TranslateTextureTarget(TextureTarget value) noexcept -> GLenum {
  using enum TextureTarget;
  switch (value) {
  case TEXTURE_1D:
    return GL_TEXTURE_1D;
  case TEXTURE_2D:
    return GL_TEXTURE_2D;
  case TEXTURE_3D:
    return GL_TEXTURE_3D;
  case TEXTURE_CUBE_MAP:
    return GL_TEXTURE_CUBE_MAP;
  }
  return 0;
}
static auto TranslateTextureParameter(TextureParameter value) noexcept -> GLenum {
  using enum TextureParameter;
  switch (value) {
  case TEXTURE_MIN_FILTER:
    return GL_TEXTURE_MIN_FILTER;
  case TEXTURE_MAG_FILTER:
    return GL_TEXTURE_MAG_FILTER;
  case TEXTURE_MIN_LOD:
    return GL_TEXTURE_MIN_LOD;
  case TEXTURE_MAX_LOD:
    return GL_TEXTURE_MAX_LOD;
  case TEXTURE_BASE_LEVEL:
    return GL_TEXTURE_BASE_LEVEL;
  case TEXTURE_MAX_LEVEL:
    return GL_TEXTURE_MAX_LEVEL;
  case TEXTURE_WRAP_S:
    return GL_TEXTURE_WRAP_S;
  case TEXTURE_WRAP_T:
    return GL_TEXTURE_WRAP_T;
  case TEXTURE_WRAP_R:
    return GL_TEXTURE_WRAP_R;
  case TEXTURE_PRIORITY:
    return GL_TEXTURE_PRIORITY;
  }
  return 0;
}
static auto TranslateTextureFilter(TextureFilter value) noexcept -> GLenum {
  using enum TextureFilter;
  switch (value) {
  case LINEAR:
    return GL_LINEAR;
  case NEAREST:
    return GL_NEAREST;
  case LINEAR_MIPMAP_LINEAR:
    return GL_LINEAR_MIPMAP_LINEAR;
  case NEAREST_MIPMAP_NEAREST:
    return GL_NEAREST_MIPMAP_NEAREST;
  case NEAREST_MIPMAP_LINEAR:
    return GL_NEAREST_MIPMAP_LINEAR;
  case LINEAR_MIPMAP_NEAREST:
    return GL_LINEAR_MIPMAP_NEAREST;
  }
  return 0;
}
static auto TranslateTextureWrap(TextureWrap value) noexcept -> GLenum {
  using enum TextureWrap;
  switch (value) {
  case REPEAT:
    return GL_REPEAT;
  case CLAMP_TO_EDGE:
    return GL_CLAMP_TO_EDGE;
  case CLAMP_TO_BORDER:
    return GL_CLAMP_TO_BORDER;
  }
  return 0;
}

} // namespace rona
