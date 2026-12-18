#include "GLProgram.hpp"
#include "GLShader.hpp"
#include "error/Exception.hpp"
#include "logger/Logger.hpp"

#include "glad/glad.h"

namespace rona {
static auto GetProgramiv(GLuint program, GLenum pname) -> int {
  int params{};
  ::glGetProgramiv(program, pname, &params);
  return params;
}

GLProgram::~GLProgram() {
  Delete();
}
auto GLProgram::Delete() noexcept -> void {
  if (!IsValid()) return;
  Logger::Debug("GLProgram::Delete(): Deleting program object with id {}.", id.value);
  ::glDeleteProgram(std::exchange(id.value, 0));
}
auto GLProgram::Create() noexcept -> void {
  Delete();
  id.value = ::glCreateProgram();
  Logger::Debug("GLProgram::Create(): Program object create, id: {}.", id.value);
}

auto GLProgram::AttachShader(const GLShader* shader) noexcept -> void {
  if (!IsValid()) return;
  Logger::Debug("GLProgram::AttachShader(): Attaching shader to program with id {}.", id.value);
  ::glAttachShader(id.value, shader->id.value);
}
auto GLProgram::Link() -> void {
  if (!IsValid()) throw Exception("GLProgram::Link(): Program object is not valid.");
  Logger::Debug("GLProgram::Link(): Linking program. id: {}.", id.value);
  ::glLinkProgram(id.value);
  if (GetProgramiv(id.value, GL_LINK_STATUS) == GL_FALSE) {
    Delete();
    throw Exception("GLProgram::Link(): Failed to link program.");
  }
  is_linked = true;
}
auto GLProgram::IsValid() const noexcept -> bool { return id.value != 0; }
auto GLProgram::GetInfoLog() const noexcept -> std::string {
  if (!IsValid()) return std::string();
  char buffer[PROGRAM_INFO_LOG_BUFFER_SIZE];
  ::glGetProgramInfoLog(id.value, PROGRAM_INFO_LOG_BUFFER_SIZE, NULL, buffer);
  return std::string(buffer);
}

GLProgram::GLProgram(GLProgram&& rhs) {
  Delete();
  id.value = std::exchange(rhs.id.value, 0);
  is_linked = rhs.is_linked;
}
auto GLProgram::operator=(GLProgram&& rhs) -> GLProgram& {
  Delete();
  id.value = std::exchange(rhs.id.value, 0);
  is_linked = rhs.is_linked;
  return *this;
}

} // namespace rona
