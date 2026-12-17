#include "ShaderProgram.hpp"

#include "error/Exception.hpp"
#include "glad/glad.h"
#include "logger/Logger.hpp"

#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <filesystem>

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

static auto LoadFromFile(std::string_view path) -> std::string {
  auto stream = std::fstream(path.data());
  std::stringstream sstr;
  sstr << stream.rdbuf();
  return sstr.str();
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
  Logger::Debug("ShaderProgram: Destroying shader with id {}.", program.value);
  glDeleteProgram(std::exchange(program.value, 0));
}

auto ShaderProgram::Upload(const char* vs_source, const char* fs_source) -> void {

  ShaderID vs = ShaderID(::glCreateShader(GL_VERTEX_SHADER));
  ShaderID fs = ShaderID(::glCreateShader(GL_FRAGMENT_SHADER));

  ::glShaderSource(vs.value, 1, &vs_source, 0);
  ::glShaderSource(fs.value, 1, &fs_source, 0);

  ::glCompileShader(vs.value);
  if (GetShaderiv(vs, GL_COMPILE_STATUS) == GL_FALSE)
    throw Exception("ShaderProgram::Upload(): Failed to compile vertex shader. Error:\n{}", GetShaderInfoLog(vs));
  ::glCompileShader(fs.value);
  if (GetShaderiv(fs, GL_COMPILE_STATUS) == GL_FALSE)
    throw Exception("ShaderProgram::Upload(): Failed to compile fragment shader. Error:\n{}", GetShaderInfoLog(fs));

  program = ProgramID(::glCreateProgram());
  ::glAttachShader(program.value, vs.value);
  ::glAttachShader(program.value, fs.value);

  ::glLinkProgram(program.value);
  if (GetProgramiv(program, GL_LINK_STATUS) == GL_FALSE)
    throw Exception("ShaderProgram::Upload(): Failed to link program.");
}
auto ShaderProgram::Load(std::string_view vs_path, std::string_view fs_path) -> void {
  Logger::Debug("ShaderProgram::Load(): Loading shader.\n\tVS Path: {}.\n\tFS Path: {}.", vs_path, fs_path);
  if (!std::filesystem::exists(vs_path))
    throw Exception("ShaderProgram::Load(): Vertex shader path doesn't exist. Path: {}", vs_path);
  if (!std::filesystem::exists(fs_path))
    throw Exception("ShaderProgram::Load(): Fragment shader path doesn't exist. Path: {}", fs_path);

  auto vs_str = LoadFromFile(vs_path);
  auto fs_str = LoadFromFile(fs_path);

  const char* vs_source = vs_str.c_str();
  const char* fs_source = fs_str.c_str();

  Upload(vs_source, fs_source);
  Logger::Debug("ShaderProgram::Load(): Complete.\n");
}
auto ShaderProgram::LoadFromDir(std::string_view dir_path) -> void {
  Load(std::string(dir_path) + "/vs.glsl" , std::string(dir_path) + "/fs.glsl");
}

} // namespace rona
