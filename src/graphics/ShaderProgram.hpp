#pragma once
#include <string_view>
#include "types/GLTypes.hpp"

namespace rona {
class ShaderProgram {
public:
  ProgramID program;

  ShaderProgram() = default;
  ShaderProgram(std::string_view vs_path, std::string_view fs_path);

  ~ShaderProgram();
  auto Destoy() -> void;
  
  auto Upload(const char* vs_source, const char* fs_source) -> void;
  auto LoadSources(std::string_view vs_path, std::string_view fs_path) -> void;
  auto Load(std::string_view vs_path, std::string_view fs_path) -> void;
  auto LoadFromDir(std::string_view dir_path) -> void;
  
};
} // namespace rona
