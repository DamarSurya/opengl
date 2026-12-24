#include "GLVertexArray.hpp"
#include "glad/glad.h"

#include "logger/Logger.hpp"

namespace rona {
GLVertexArray::~GLVertexArray() {
  this->Delete();
}
auto GLVertexArray::Delete() noexcept -> void {
  if (!IsValid()) return;
  Logger::Debug("GLVertexArray::Delete(): Deleting vertex array. id: {}.", this->id);
  glDeleteVertexArrays(1, &this->id); 
}

auto GLVertexArray::Gen() noexcept -> void {
  Logger::Debug("GLVertexArray::Gen(): Generating vertex array...");
  this->Delete();
  glGenVertexArrays(1, &this->id);
  
  Logger::Debug("GLVertexArray::Gen(): Vertex array generated. id: {}.", this->id);
}
auto GLVertexArray::Bind() const noexcept -> void {
  glBindVertexArray(this->id);
}
auto GLVertexArray::UnBind() const noexcept -> void {
  glBindVertexArray(0);
}
auto GLVertexArray::IsValid() const noexcept -> bool { return this->id != 0; }


GLVertexArray::GLVertexArray(GLVertexArray&& rhs) noexcept {
  this->Delete();
  id = std::exchange(rhs.id, 0);
}
auto GLVertexArray::operator=(GLVertexArray&& rhs) noexcept -> GLVertexArray& {
  this->Delete();
  id = std::exchange(rhs.id, 0);
  return *this;
}

} // namespace rona
