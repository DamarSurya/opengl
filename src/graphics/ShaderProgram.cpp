#include "ShaderProgram.hpp"
#include <fstream>
#include <sstream>
#include <filesystem>

#include "GLShader.hpp"
#include "error/Exception.hpp"
#include "logger/Logger.hpp"

namespace rona {
static auto LoadSourceFromFile(std::string_view path) -> std::string {
  if (!std::filesystem::exists(path)) throw Exception("Failed to file source, file doesn't exit. Path: {}.", path);
  auto stream = std::fstream(path.data());
  auto sstr = std::stringstream();
  sstr << stream.rdbuf();
  return sstr.str();
}

ShaderProgram::ShaderProgram(std::string vs_path, std::string fs_path){
  this->Load(vs_path, fs_path);
} ShaderProgram::ShaderProgram(const char* const* vs_source, const char* const* fs_source) {
  this->Upload(vs_source, fs_source);
}

auto ShaderProgram::Upload(const char* const* vs_source, const char* const* fs_source) -> void {
  GLShader vs, fs;
  vs.Create(GL_VERTEX_SHADER);
  fs.Create(GL_FRAGMENT_SHADER);

  vs.Source(1, vs_source);
  fs.Source(1, fs_source);

  vs.Compile();
  fs.Compile();
  
  this->program.Create();
  this->program.AttachShader(&vs);
  this->program.AttachShader(&fs);
  this->program.Link();
}
auto ShaderProgram::Load(std::string vs_path, std::string fs_path) -> void {
  auto vs_str = LoadSourceFromFile(vs_path);
  auto fs_str = LoadSourceFromFile(fs_path);
  auto vs_src = vs_str.c_str();
  auto fs_src = fs_str.c_str();

  this->Upload(&vs_src, &fs_src);
}
auto ShaderProgram::Load(const char* const* vs_source, const char* const* fs_source) -> void {
  this->Upload(vs_source, fs_source);
}

auto ShaderProgram::Use() const noexcept -> void {
  glUseProgram(this->program.id);
}
} // namespace rona
