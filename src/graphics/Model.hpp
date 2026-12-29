#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include "types/Types.hpp"

#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include "resource/ResourceInterface.hpp"

namespace rona {

class Mesh {
public:
  ui32 vao, vbo, ebo;
  std::size_t num_vertices{0};
  std::size_t num_indices{0};
  bool has_faces{false};
  bool has_normals{false};
  bool has_uvs{false};
  bool has_vertex_colors{false};
};

class Model : public ResourceInterface {
public:
  std::vector<Mesh> meshes;

  Model() = default;
  Model(const std::string& path, unsigned int importFlags);


  auto Load(const std::string& path, unsigned int importFlags) -> void;
  auto ProcessScene(const aiScene* scene) -> void;
  auto ProcessNode(const aiScene* scene, aiNode* node) -> void;
  auto ProcessMesh(aiMesh* mesh) -> void;

  
};
}
