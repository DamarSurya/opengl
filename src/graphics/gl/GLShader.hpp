#pragma once
#include <string>

#include "types/Types.hpp"
#include "glad/glad.h"

namespace rona {
class GLShader {
public:
  ui32 id{0};
  
  static constexpr std::size_t INFO_LOG_BUFFER_SIZE = 1024;
  GLShader() = default;
  ~GLShader() noexcept;
  auto Delete() noexcept -> void;
  auto Create(::GLenum type) noexcept -> void;
  auto Source(std::size_t count, const char* const* source) noexcept -> void;

  auto Compile() -> void;
  auto Bind(::GLenum type) const noexcept -> void;
  auto IsValid() const noexcept -> bool;
  auto GetInfoLog() const noexcept -> std::string;

  GLShader(const GLShader& ) = delete;
  auto operator=(const GLShader& ) = delete;
  GLShader(GLShader&& rhs);
  auto operator=(GLShader&& rhs) -> GLShader&;
};
}
