#pragma once
#include "types/Types.hpp"
#include "types/GLTypes.hpp"

#include <string>

namespace rona {
class GLShader;

constexpr auto PROGRAM_INFO_LOG_BUFFER_SIZE = 512;

class ID_Tag_Program;
using ProgramID = ID_Type<ui32, ID_Tag_Program>;



class GLProgram {
public:
  ProgramID id;
  bool is_linked{false};

  
  GLProgram() = default;
  ~GLProgram();
  auto Delete() noexcept -> void;
  auto Create() noexcept -> void;
  auto AttachShader(const GLShader* shader) noexcept -> void;
  auto Link() -> void;
  auto IsValid() const noexcept -> bool;

  auto GetInfoLog() const noexcept -> std::string;

  GLProgram(GLProgram&& rhs);
  GLProgram(const GLProgram& rhs) = delete;
  auto operator=(GLProgram&& rhs) -> GLProgram&;
  auto operator=(const GLProgram& rhs) -> GLProgram& = delete;
};
}
