#include "GLProgram.hpp"
#include <utility>

#include "error/Exception.hpp"
#include "glad/glad.h"
#include "graphics/gl/GLShader.hpp"
#include "logger/Logger.hpp"

namespace rona {
auto GetProgramiv(ui32 program, ::GLenum pname) noexcept -> int {
  int params{0};
  glGetProgramiv(program, pname, &params);
  return params;
}

GLProgram::~GLProgram() noexcept {
  this->Delete();
}
auto GLProgram::Delete() noexcept -> void {
  if (!IsValid())
    return;
  Logger::Debug("GLProgram::Delete(): Deleting program. id: {}.", this->id);
  glDeleteProgram(std::exchange(this->id, 0));
}
auto GLProgram::Create() noexcept -> void {
  Logger::Debug("GLProgram::Create(): Creating program...");
  this->Delete();
  this->id = glCreateProgram();
  Logger::Debug("GLProgram::Create(): Program created. id: {}.", this->id);
}
auto GLProgram::AttachShader(const GLShader* shader) noexcept -> void {
  glAttachShader(this->id, shader->id);
}
auto GLProgram::Link() -> void {
  glLinkProgram(this->id);
  if (GetProgramiv(this->id, GL_LINK_STATUS) == GL_FALSE) {
    throw Exception("GLProgram::Link(): Failed to link program. id: {}, Error: {}", this->id, this->GetInfoLog());
  }
}

auto GLProgram::Use() const noexcept -> void {
  glUseProgram(this->id);
}
auto GLProgram::IsValid() const noexcept -> bool { return this->id != 0; }
auto GLProgram::GetInfoLog() const noexcept -> std::string {
  char buffer[INFO_LOG_BUFFER_SIZE];
  glGetProgramInfoLog(this->id, INFO_LOG_BUFFER_SIZE, NULL, buffer);
  return std::string(buffer);
}

GLProgram::GLProgram(GLProgram&& rhs) {
  Delete();
  id = std::exchange(rhs.id, 0);
}
auto GLProgram::operator=(GLProgram&& rhs) -> GLProgram& {
  Delete();
  id = std::exchange(rhs.id, 0);
  return *this;
}

} // namespace rona
