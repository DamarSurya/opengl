#include "Texture.hpp"
#include "glad/glad.h"

#include <filesystem>
#include <utility>

#include "error/Exception.hpp"
#include "logger/Logger.hpp"
  #define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

namespace rona {

Texture::~Texture() {
  Delete();
}
auto Texture::Delete() -> void {
  if (id == 0)
    return;
  Logger::Debug("Texture::Delete(): Deleting texture. id: {}.", id);
  glDeleteTextures(1, &id);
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
} // namespace rona
