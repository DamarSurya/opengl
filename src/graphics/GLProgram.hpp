#pragma once
#include <string>
#include "types/Types.hpp"

namespace rona {
class GLShader;
class GLProgram {
public:
  ui32 id{0};
  static constexpr std::size_t INFO_LOG_BUFFER_SIZE = 512;

  GLProgram() = default;
  ~GLProgram() noexcept;
  auto Delete() noexcept -> void;
  auto Create() noexcept -> void;
  auto AttachShader(const GLShader* shader) noexcept -> void;
  auto Link() -> void;

  auto Use() const noexcept -> void;
  auto IsValid() const noexcept -> bool;
  auto GetInfoLog() const noexcept -> std::string;

  GLProgram(const GLProgram& ) = delete;
  auto operator=(const GLProgram& ) = delete;
  GLProgram(GLProgram&& rhs);
  auto operator=(GLProgram&& rhs) -> GLProgram&;
};
}
