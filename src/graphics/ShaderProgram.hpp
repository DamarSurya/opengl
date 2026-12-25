#pragma once
#include "GLProgram.hpp"
#include "glm/mat4x4.hpp"

namespace rona {
class ShaderProgram {
public:
  GLProgram program;
  
  ShaderProgram() = default;
  ShaderProgram(std::string vs_path, std::string fs_path);
  ShaderProgram(const char* const* vs_source, const char* const* fs_source);

  auto Upload(const char* const* vs_source, const char* const* fs_source) -> void;
  auto LoadSources(std::string vs_path, std::string fs_path) -> void;
  auto Load(std::string vs_path, std::string fs_path) -> void;
  auto Load(const char* const* vs_source, const char* const* fs_source) -> void;

  auto Use() const noexcept -> void;
  auto GetUniformLocation(std::string_view name) const noexcept -> int;
  auto SetMat4(std::string_view name, const glm::mat4& mat) const noexcept -> void;
  auto SetVec3(std::string_view name, const glm::vec3& vec) const noexcept -> void;
  auto Set1f(std::string_view name, float value) const noexcept -> void;

  ShaderProgram(const ShaderProgram& ) = delete;
  auto operator=(const ShaderProgram& ) = delete;
  ShaderProgram(ShaderProgram&& rhs);
  auto operator=(ShaderProgram&& rhs);
};
}

