#pragma once
#include "types/Types.hpp"
#include <string>
#include <unordered_map>
#include <vector>

#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include "resource/ResourceHandle.hpp"
#include "resource/ResourceInterface.hpp"

#include "Mesh.hpp"

namespace rona {

class Model : public ResourceInterface {
public:
  std::vector<Mesh> meshes;

  Model() = default;
  Model(const std::string& path, unsigned int importFlags);
  template <std::size_t Tsize>
  inline Model(std::array<Mesh, Tsize> p_meshes) {
    for (auto& mesh : p_meshes) {
      meshes.emplace_back(std::move(mesh));
    }
  }

  auto Load(const std::string& path, unsigned int importFlags) -> void;
  auto ProcessScene(const aiScene* scene) -> void;
  auto ProcessNode(const aiScene* scene, aiNode* node) -> void;
  auto ProcessMesh(aiMesh* mesh) -> void;

  auto Render() const -> void;
};

using ModelHandle = ResourceHandle<Model>;

} // namespace rona
