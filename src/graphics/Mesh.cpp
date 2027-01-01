#include "Mesh.hpp"
#include <utility>


namespace rona {

Mesh::Mesh(Mesh&& rhs) {
  *this = std::move(rhs);
}
auto Mesh::operator=(Mesh&& rhs) -> Mesh& {
  vao = std::exchange(rhs.vao, 0);
  vbo = std::exchange(rhs.vbo, 0);
  ebo = std::exchange(rhs.ebo, 0);

  num_vertices = std::exchange(rhs.num_vertices, 0);
  num_indices = std::exchange(rhs.num_indices, 0);
  has_faces = std::exchange(rhs.has_faces, false);
  has_normals = std::exchange(rhs.has_normals, false);
  has_uvs = std::exchange(rhs.has_uvs, false);
  has_vertex_colors = std::exchange(rhs.has_vertex_colors, false);
  return *this;
}
} // namespace rona
