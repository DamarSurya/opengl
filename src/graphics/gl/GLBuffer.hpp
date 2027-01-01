#pragma once
#include "types/Types.hpp"
#include "glad/glad.h"

namespace rona {
class GLBuffer {
public:
  ui32 id{0};

  GLBuffer() = default;
  ~GLBuffer();
  auto Delete() noexcept -> void;
  auto Gen() noexcept -> void;

  auto Bind(::GLenum target) const noexcept -> void;
  auto UnBind(::GLenum target) const noexcept -> void;
  auto BufferData(::GLenum target, std::size_t size, const void* data, ::GLenum usage) const noexcept -> void;
  auto BufferSubData(::GLenum target, std::size_t offset, std::size_t size, const void* data) const noexcept -> void;
  auto BindBufferBase(::GLenum target, ui32 index) noexcept -> void;
  auto BindBufferRange(::GLenum target, ui32 index, std::size_t offset, std::size_t size) noexcept -> void;
  auto IsValid() const noexcept -> bool;

  GLBuffer(const GLBuffer& ) = delete;
  auto operator=(const GLBuffer& ) -> GLBuffer& = delete;
  GLBuffer(GLBuffer&& rhs) noexcept;
  auto operator=(GLBuffer&& rhs) noexcept -> GLBuffer&;
};
}
