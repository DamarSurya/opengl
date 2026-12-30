#pragma once
#include "gl/GLProgram.hpp"
#include "resource/ResourceInterface.hpp"
#include "resource/ResourceHandle.hpp"
#include <vector>

#include "math/math.hpp"

namespace rona {
enum class ShaderType {
  VSFS
};

class ShaderProgram : public ResourceInterface {
public:
  ShaderProgram() = default;
  ~ShaderProgram();

  auto GetID() const noexcept -> ui32;
  auto Use() const noexcept -> void;
  auto GetUniformBlockIndex(std::string_view name) const noexcept -> int;
  auto UniformBlockBinding(std::string_view name, ui32 blockBinding) const noexcept -> void;
  auto GetUniformLocation(std::string_view name) const noexcept -> int;
  auto SetMat4(std::string_view name, const math::matrix4& mat) const noexcept -> void;
  auto SetVec4(std::string_view name, const math::vector4& vec) const noexcept -> void;
  auto SetVec3(std::string_view name, const math::vector3& vec) const noexcept -> void;
  auto SetVec2(std::string_view name, const math::vector2& vec) const noexcept -> void;
  auto Set1f(std::string_view name, float value) const noexcept -> void;
  auto Set1i(std::string_view name, int value) const noexcept -> void;

  ShaderProgram(const ShaderProgram&) = delete;
  auto operator=(const ShaderProgram&) = delete;
  ShaderProgram(ShaderProgram&& rhs) = default;
  auto operator=(ShaderProgram&& rhs) -> ShaderProgram& = default;

private:
  GLProgram _program;
  ShaderType _type;

  ShaderProgram(GLProgram program, ShaderType type) : _program(std::move(program)), _type(type) {}

  friend auto LoadShader_VSFS(std::string_view dirPath) -> ShaderProgram;
  friend auto LoadShader_VSFS(std::array<std::string, 2> sources) -> ShaderProgram;
};

auto LoadShader_VSFS(std::string_view dirPath) -> ShaderProgram;
auto LoadShader_VSFS(std::array<std::string, 2> sources) -> ShaderProgram;

using ShaderHandle = ResourceHandle<ShaderProgram>;

} // namespace rona
