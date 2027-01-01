#include "GLBuffer.hpp"
#include "logger/Logger.hpp"
namespace rona {
GLBuffer::~GLBuffer() {
  this->Delete();
}
auto GLBuffer::Delete() noexcept -> void {
  if (!IsValid())
    return;
  Logger::Debug("GLBuffer::Delete(): Deleting buffer. id: {}.", this->id);
  glDeleteBuffers(1, &this->id);
}
auto GLBuffer::Gen() noexcept -> void {
  Logger::Debug("GLBuffer::Gen(): Generating buffer object.");
  this->Delete();
  glGenBuffers(1, &this->id);
  Logger::Debug("GLBuffer::Gen(): Generated. ID: {}", this->id);
}

auto GLBuffer::Bind(::GLenum target) const noexcept -> void {
  glBindBuffer(target, this->id);
}
auto GLBuffer::UnBind(::GLenum target) const noexcept -> void {
  glBindBuffer(target, this->id);
}
auto GLBuffer::BufferData(::GLenum target, std::size_t size, const void* data, ::GLenum usage) const noexcept -> void {
  glBufferData(target, static_cast<::GLsizeiptr>(size), data, usage);
}
auto GLBuffer::BufferSubData(::GLenum target, std::size_t offset, std::size_t size, const void* data) const noexcept -> void {
  glBufferSubData(target, static_cast<::GLintptr>(offset), static_cast<::GLsizeiptr>(size), data);
}
auto GLBuffer::IsValid() const noexcept -> bool { return this->id != 0; }
auto GLBuffer::BindBufferBase(::GLenum target, ui32 index) noexcept -> void {
  glBindBufferBase(target, index, id);
}
auto GLBuffer::BindBufferRange(::GLenum target, ui32 index, std::size_t offset, std::size_t size) noexcept -> void {
  glBindBufferRange(target, index, id, static_cast<GLintptr>(offset), static_cast<GLsizeiptr>(size));
}

GLBuffer::GLBuffer(GLBuffer&& rhs) noexcept {
  this->Delete();
  id = std::exchange(rhs.id, 0);
}
auto GLBuffer::operator=(GLBuffer&& rhs) noexcept -> GLBuffer& {
  this->Delete();
  id = std::exchange(rhs.id, 0);
  return *this;
}

} // namespace rona
