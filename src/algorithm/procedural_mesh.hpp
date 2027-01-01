#pragma once
#include <cstddef>

#include "math/math.hpp"
#include "graphics/Model.hpp"
#include "glad/glad.h"


namespace rona {
inline auto GenerateGrid(std::size_t size) -> Model {
  auto center = math::vector3(0);
  auto bottom_left = center - math::vector3(size * 0.5f, 0, size * 0.5f);

  std::vector<float> vertices;
  std::vector<unsigned int> indices;

  for (std::size_t i{}; i < size; ++i) {
    for (std::size_t j{}; j < size; ++j) {
      vertices.push_back(bottom_left.x + i);
      vertices.push_back(0);
      vertices.push_back(bottom_left.z + j);

      vertices.push_back(0);
      vertices.push_back(1);
      vertices.push_back(0);

      //vertices.push_back(i / static_cast<float>(size));
      //vertices.push_back(j / static_cast<float>(size));
      vertices.push_back(i);
      vertices.push_back(j);
    }
  }


  for (std::size_t i{}; i < size-1; ++i) {
    for (std::size_t j{}; j < size-1; ++j) {
      unsigned int i0 = j + i * size;
      unsigned int i1 = i0 + 1;
      unsigned int i2 = i0 + size;
      unsigned int i3 = i2 + 1;

      indices.push_back(i0);
      indices.push_back(i1);
      indices.push_back(i3);

      indices.push_back(i0);
      indices.push_back(i3);
      indices.push_back(i2);
    }
  }

  Mesh mesh;
  glGenVertexArrays(1, &mesh.vao);
  glGenBuffers(1, &mesh.vbo);
  glGenBuffers(1, &mesh.ebo);
  
  glBindVertexArray(mesh.vao);
  glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * indices.size(), indices.data(), GL_STATIC_DRAW);
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8, (void*)0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8, (void*)(sizeof(float) * 3));
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 8, (void*)(sizeof(float) * 6));
  mesh.has_faces = true;
  mesh.has_normals = true;
  mesh.has_uvs = true;
  mesh.has_vertex_colors = false;
  mesh.num_vertices = size * size;
  mesh.num_indices = indices.size();
  
  return Model(std::array<Mesh, 1>{std::move(mesh)});
}
} // namespace rona
