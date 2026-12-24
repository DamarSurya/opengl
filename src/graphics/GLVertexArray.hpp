#pragma once
#include "types/Types.hpp"

namespace rona {

class GLVertexArray {
public:
  ui32 id{0};
  
  GLVertexArray() = default;
  ~GLVertexArray();
  auto Delete() noexcept -> void;
  
  auto Gen() noexcept -> void;
  auto Bind() const noexcept -> void;
  auto UnBind() const noexcept -> void;
  auto IsValid() const noexcept -> bool;

  GLVertexArray(const GLVertexArray& ) = delete;
  auto operator=(const GLVertexArray& ) -> GLVertexArray& = delete;
  GLVertexArray(GLVertexArray&& rhs) noexcept;
  auto operator=(GLVertexArray&& rhs) noexcept -> GLVertexArray&;
};
}
