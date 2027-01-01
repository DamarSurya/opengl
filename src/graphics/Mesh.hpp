#pragma once
#include "types/Types.hpp"
namespace rona {
class Mesh {
public:
  ui32 vao{}, vbo{}, ebo{};
  std::size_t num_vertices{};
  std::size_t num_indices{};
  bool has_faces{};
  bool has_normals{};
  bool has_uvs{};
  bool has_vertex_colors{};

  Mesh() = default;
  auto Destroy() -> void;

  Mesh(const Mesh& ) = delete;
  auto operator=(const Mesh& ) -> Mesh& = delete;
  Mesh(Mesh&& rhs);
  auto operator=(Mesh&& rhs) -> Mesh&;

};
} // namespace rona
