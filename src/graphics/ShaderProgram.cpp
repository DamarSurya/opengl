#include "ShaderProgram.hpp"

#include "error/Exception.hpp"
#include "glad/glad.h"
#include "logger/Logger.hpp"

#include <string>
#include <utility>

namespace rona {

static auto GetShaderiv(ShaderID id, GLenum pname) -> int {
  int params{};
  ::glGetShaderiv(id.value, pname, &params);
  return params;
}
static auto GetProgramiv(ProgramID id, GLenum pname) -> int {
  int params{};
  ::glGetProgramiv(id.value, pname, &params);
  return params;
}
static auto GetShaderInfoLog(ShaderID id) -> std::string {
  static constexpr std::size_t bufSize = 512;
  char buffer[bufSize];
  ::glGetShaderInfoLog(id.value, bufSize, NULL, buffer);
  return std::string(buffer);
}
static auto GetProgramInfoLog(ProgramID id, GLenum pname) -> std::string {
  static constexpr std::size_t bufSize = 512;
  char buffer[bufSize];
  ::glGetProgramInfoLog(id.value, bufSize, NULL, buffer);
  return std::string(buffer);
}

ShaderProgram::ShaderProgram(std::string_view vs_path, std::string_view fs_path) {
  Load(vs_path, fs_path);
}

ShaderProgram::~ShaderProgram() {
  Destoy();
}
auto ShaderProgram::Destoy() -> void {
  if (program.value == 0)
    return;
  Logger::Debug("Shader: Destroying shader with id {}.", program.value);
  glDeleteProgram(std::exchange(program.value, 0));
}

auto ShaderProgram::Upload(const char* vs_source, const char* fs_source) -> void {
  
  ShaderID vs = ShaderID(::glCreateShader(GL_VERTEX_SHADER));
  ShaderID fs = ShaderID(::glCreateShader(GL_FRAGMENT_SHADER));

  ::glShaderSource(vs.value, 1, &vs_source, 0);
  ::glShaderSource(fs.value, 1, &fs_source, 0);

  ::glCompileShader(vs.value);
  if (GetShaderiv(vs, GL_COMPILE_STATUS) == GL_FALSE) throw Exception("ShaderProgram::Upload
  

}
auto ShaderProgram::LoadSources(std::string_view vs_path, std::string_view fs_path) -> void {
}
auto ShaderProgram::Load(std::string_view vs_path, std::string_view fs_path) -> void {
}

} // namespace rona
