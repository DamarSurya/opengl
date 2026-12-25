#include "GLShader.hpp"
#include "error/Exception.hpp"
#include "logger/Logger.hpp"

#include <utility>
namespace rona {
static auto GetShaderiv(ui32 shader, ::GLenum pname) noexcept -> int {
  int params{0};
  glGetShaderiv(shader, pname, &params);
  return params;
}

GLShader::~GLShader() noexcept {
  this->Delete();
}
auto GLShader::Delete() noexcept -> void {
  if (!IsValid())
    return;
  Logger::Debug("GLShader::Delete(): Deleting shader. id: {}.", this->id);
  glDeleteShader(std::exchange(this->id, 0));
}
auto GLShader::Create(::GLenum type) noexcept -> void {
  Logger::Debug("GLShader::Create(): Creating shader...");
  this->Delete();
  this->id = glCreateShader(type);
  Logger::Debug("GLShader::Create(): Shader created. id: {}.", this->id);
}
auto GLShader::Source(std::size_t count, const char* const* sources) noexcept -> void {
  glShaderSource(this->id, static_cast<GLsizei>(count), sources, NULL);
}
auto GLShader::Compile() -> void {
  glCompileShader(this->id);
  if (GetShaderiv(this->id, GL_COMPILE_STATUS) == GL_FALSE) {
    Logger::Critical(GetInfoLog());
    throw Exception("GLShader::Compile(): Failed to compile shader. id: {}, Error: {}", this->id, GetInfoLog());
  }
}

auto GLShader::Bind(::GLenum type) const noexcept -> void {
  glBindTexture(type, this->id);
}
auto GLShader::IsValid() const noexcept -> bool { return this->id != 0; }
auto GLShader::GetInfoLog() const noexcept -> std::string {
  char buffer[INFO_LOG_BUFFER_SIZE];
  glGetShaderInfoLog(this->id, INFO_LOG_BUFFER_SIZE, NULL, buffer);
  return std::string(buffer);
}

GLShader::GLShader(GLShader&& rhs) {
  this->Delete();
  id = std::exchange(rhs.id, 0);
}
auto GLShader::operator=(GLShader&& rhs) -> GLShader& {
  this->Delete();
  id = std::exchange(rhs.id, 0);
  return *this;
}

} // namespace rona
