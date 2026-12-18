#include "GLShader.hpp"
#include "error/Exception.hpp"
#include "glad/glad.h"

#include "logger/Logger.hpp"
#include <utility>

namespace rona {
static auto GetShaderiv(GLuint shader, GLenum pname) -> int {
  int params{};
  ::glGetShaderiv(shader, pname, &params);
  return params;
}

static auto TranslateShaderTypeToOpengl(ShaderType type) -> GLenum {
  switch (type) {
  case ShaderType::VertexShader:
    return GL_VERTEX_SHADER;
  case ShaderType::FragmenShader:
    return GL_FRAGMENT_SHADER;
  case ShaderType::GeometryShader:
    return GL_GEOMETRY_SHADER;
  default:
    return 0;
  }
}

GLShader::~GLShader() {
  Delete();
}
auto GLShader::Delete() noexcept -> void {
  if (!IsValid())
    return;
  Logger::Debug("GLShader::Delete(): Deleting shader object {}.", id.value);
  ::glDeleteShader(std::exchange(id.value, 0));
  is_compiled = false;
}
auto GLShader::Create(ShaderType shader_type) noexcept -> void {
  Delete();
  id.value = ::glCreateShader(TranslateShaderTypeToOpengl(shader_type));
  Logger::Debug("GLShader::Create(): New shader object created, id: {}.", id.value);
  type = shader_type;
}
auto GLShader::Source(const char** src) -> void {
  if (!IsValid())
    throw Exception("GLShader::Compile(): Object is not valid or not yet created.");
  Logger::Debug("GLShader::Source(): Attaching shader source, id: {}", id.value);
  ::glShaderSource(id.value, 1, src, NULL);
}
auto GLShader::Compile() -> void {
  if (!IsValid())
    throw Exception("GLShader::Compile(): Shader object is not valid or not yet created.");
  Logger::Debug("GLShader::Source(): Compiling shader, id: {}", id.value);
  ::glCompileShader(id.value);
  if (GetShaderiv(id.value, GL_COMPILE_STATUS) == GL_FALSE) {
    Delete();
    throw Exception("GLShader::Compile(): Failed to compile shader object, id: {}, InfoLog: {}", id.value, GetInfoLog());
  }
  is_compiled = true;
}

auto GLShader::IsValid() const noexcept -> bool {
  return id.value != 0;
}
auto GLShader::GetInfoLog() const noexcept -> std::string {
  if (!IsValid())
    return std::string();
  char buffer[SHADER_INFO_LOG_BUFFER_SIZE];
  ::glGetShaderInfoLog(id.value, SHADER_INFO_LOG_BUFFER_SIZE, NULL, buffer);
  return std::string(buffer);
}

GLShader::GLShader(GLShader&& rhs) {
  Delete();
  id.value = std::exchange(rhs.id.value, 0);
  type = rhs.type;
  is_compiled = rhs.is_compiled;
}
auto GLShader::operator=(GLShader&& rhs) -> GLShader& {
  Delete();
  id.value = std::exchange(rhs.id.value, 0);
  type = rhs.type;
  is_compiled = rhs.is_compiled;  
  return *this;
}

} // namespace rona
