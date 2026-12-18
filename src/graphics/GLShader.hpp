#pragma once
#include "types/Types.hpp"
#include "types/ID_Type.hpp"

#include <string>

namespace rona {

constexpr size_t SHADER_INFO_LOG_BUFFER_SIZE = 512;

class ID_Tag_Shader;
using ShaderID = ID_Type<ui32, ID_Tag_Shader>;

enum class ShaderType : ui32 {
  Unknown,
  VertexShader,
  FragmenShader,
  GeometryShader,
};

class GLShader {
public:
  ShaderID id;
  ShaderType type{ShaderType::Unknown};
  bool is_compiled{false};

  GLShader() = default;
  ~GLShader();
  auto Delete() noexcept -> void;
  auto Create(ShaderType shader_type) noexcept -> void;
  auto Source(const char** src) -> void;
  auto Compile() -> void;
  auto IsValid() const noexcept -> bool;

  auto GetInfoLog() const noexcept -> std::string;
 
  GLShader(GLShader&& rhs);
  GLShader(const GLShader& rhs) = delete;
  auto operator=(GLShader&& rhs) -> GLShader&;
  auto operator=(const GLShader& rhs) -> GLShader& = delete;


};
};
