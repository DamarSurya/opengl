#include "Model.hpp"
#include <assimp/Importer.hpp>

#include "error/Exception.hpp"

namespace rona {
auto Model::Load(const std::string& path, unsigned int importFlags) -> void {
  auto importer = Assimp::Importer();
  auto scene = importer.ReadFile(path.data(), importFlags);
  if (scene == nullptr || scene->mFlags == AI_SCENE_FLAGS_INCOMPLETE)
    throw Exception("Model: Failed to load scene.");

  this->ProcessScene(scene);
}
auto Model::ProcessScene(const aiScene* scene) -> void {
  auto root_node = scene->mRootNode;

  this->ProcessNode(scene, root_node);
}
auto Model::ProcessNode(const aiScene* scene, aiNode* node) -> void {
  if (node->mNumMeshes > 0) {
    for (unsigned int i{}; i < node->mNumMeshes; ++i) {
      this->ProcessMesh(scene->mMeshes[node->mMeshes[i]]);
    }
  }

  // recursive
  for (unsigned int i{}; i < node->mNumChildren; ++i) {
    this->ProcessNode(scene, node->mChildren[i]);
  }
}
auto Model::ProcessMesh(aiMesh* mesh) -> void {
  if (!mesh->HasPositions())
    return;

  std::vector<float> vertices;
  std::vector<unsigned int> indices;
  unsigned int numVerts = mesh->mNumVertices;
  unsigned int numFaces = mesh->mNumFaces;

  for (unsigned int i{}; i < numVerts; ++i) {
    auto& pos = mesh->mVertices[i];
    vertices.emplace_back(pos.x);
    vertices.emplace_back(pos.y);
    vertices.emplace_back(pos.z);
  }
  if (mesh->HasNormals()) {
    for (unsigned int i{}; i < numVerts; ++i) {
      auto& norms = mesh->mNormals[i];
      vertices.emplace_back(norms.x);
      vertices.emplace_back(norms.y);
      vertices.emplace_back(norms.z);
    }
  }
  if (mesh->HasTextureCoords(0)) {
    for (unsigned int i{}; i < numVerts; ++i) {
      auto& uv = mesh->mTextureCoords[0][i];
      vertices.emplace_back(uv.x);
      vertices.emplace_back(uv.y);
    }
    
  }
  
  for (unsigned int faceIndex{}; faceIndex < mesh->mNumFaces; ++faceIndex) {
    auto& face = mesh->mFaces[faceIndex];
    for (unsigned int i{}; i < 3; ++i) {
      indices.emplace_back(face.mIndices[i]);
    }
  }
  
  

}

} // namespace rona
