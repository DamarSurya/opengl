#include "ShaderProgram.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>

#include "error/Exception.hpp"
#include "gl/GLShader.hpp"
#include "logger/Logger.hpp"
#include <glm/gtc/type_ptr.hpp>

namespace rona {
static auto LoadSourceFromFile(std::string_view path) -> std::string {
  if (!std::filesystem::exists(path))
    throw Exception("Failed to file source, file doesn't exit. Path: {}.", path);
  auto stream = std::fstream(path.data());
  auto sstr = std::stringstream();
  sstr << stream.rdbuf();
  return sstr.str();
}


ShaderProgram::~ShaderProgram() {
  Logger::Debug("ShaderProgram: Destroying shader program. id: {}", _program.id);
}

auto ShaderProgram::GetID() const noexcept -> ui32 { return _program.id; }
auto ShaderProgram::Use() const noexcept -> void {
  glUseProgram(_program.id);
}

auto ShaderProgram::GetUniformBlockIndex(std::string_view name) const noexcept -> int {
  return glGetUniformBlockIndex(_program.id, name.data());
}
auto ShaderProgram::UniformBlockBinding(std::string_view name, ui32 blockBinding) const noexcept -> void {
  glUniformBlockBinding(_program.id, GetUniformBlockIndex(name), blockBinding);
}
auto ShaderProgram::GetUniformLocation(std::string_view name) const noexcept -> int {
  int loc = glGetUniformLocation(_program.id, name.data());
  if (loc == -1)
    Logger::Critical("GetUniformLocation(): Couldn't find uniform location. Name: {}.", name);
  return loc;
}
auto ShaderProgram::SetMat4(std::string_view name, const math::matrix4& mat) const noexcept -> void {
  glUniformMatrix4fv(this->GetUniformLocation(name), 1, GL_FALSE, &mat[0][0]);
}
auto ShaderProgram::SetVec4(std::string_view name, const math::vector4& vec) const noexcept -> void {
  glUniform4f(this->GetUniformLocation(name), vec.x, vec.y, vec.z, vec.w);
}
auto ShaderProgram::SetVec3(std::string_view name, const math::vector3& vec) const noexcept -> void {
  glUniform3f(this->GetUniformLocation(name), vec.x, vec.y, vec.z);
}
auto ShaderProgram::SetVec2(std::string_view name, const math::vector2& vec) const noexcept -> void {
  glUniform2f(this->GetUniformLocation(name), vec.x, vec.y);
}
auto ShaderProgram::Set1f(std::string_view name, float value) const noexcept -> void {
  glUniform1f(this->GetUniformLocation(name), value);
}
auto ShaderProgram::Set1i(std::string_view name, int value) const noexcept -> void {
  glUniform1i(this->GetUniformLocation(name), value);
}


auto LoadShader_VSFS(std::string_view dirPath) -> ShaderProgram {
  auto vs_path = std::filesystem::path();
  auto fs_path = std::filesystem::path();
  return LoadShader_VSFS(std::array<std::string, 2>{LoadSourceFromFile(std::string(dirPath) + "/vs.glsl"), LoadSourceFromFile(std::string(dirPath) + "/fs.glsl")});
}
auto LoadShader_VSFS(std::array<std::string, 2> sources) -> ShaderProgram {
  GLShader vs, fs;
  vs.Create(GL_VERTEX_SHADER);
  fs.Create(GL_FRAGMENT_SHADER);

  auto vs_source = sources[0].c_str();
  auto fs_source = sources[1].c_str();
  vs.Source(1, &vs_source);
  fs.Source(1, &fs_source);

  vs.Compile();
  fs.Compile();

  GLProgram program;
  program.Create();
  program.AttachShader(&vs);
  program.AttachShader(&fs);
  program.Link();
  return ShaderProgram(std::move(program), ShaderType::VSFS);
}

} // namespace rona
