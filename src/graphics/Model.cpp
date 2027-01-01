#include "Model.hpp"
#include <assimp/Importer.hpp>

#include "error/Exception.hpp"
#include "glad/glad.h"

#include "logger/Logger.hpp"

namespace rona {

Model::Model(const std::string& path, unsigned int importFlags) {
  Load(path, importFlags);
}


auto Model::Load(const std::string& path, unsigned int importFlags) -> void {
  auto importer = Assimp::Importer();
  auto scene = importer.ReadFile(path.data(), importFlags);
  if (scene == nullptr || scene->mFlags == AI_SCENE_FLAGS_INCOMPLETE) {
    throw Exception("Model: Failed to load scene.");
  }

  Logger::Debug("Processing scene.");
  this->ProcessScene(scene);
}
auto Model::ProcessScene(const aiScene* scene) -> void {
  auto root_node = scene->mRootNode;

  Logger::Debug("Processing node.");
  this->ProcessNode(scene, root_node);
}
auto Model::ProcessNode(const aiScene* scene, aiNode* node) -> void {
  if (node->mNumMeshes > 0) {
    for (unsigned int i{}; i < node->mNumMeshes; ++i) {
      Logger::Debug("Processing mesh.");
      this->ProcessMesh(scene->mMeshes[node->mMeshes[i]]);
    }
  }
  // recursive
  for (unsigned int i{}; i < node->mNumChildren; ++i) {
    Logger::Debug("Processing node.");
    this->ProcessNode(scene, node->mChildren[i]);
  }
}
auto Model::ProcessMesh(aiMesh* mesh) -> void {
  if (!mesh->HasPositions())
    return;

  std::vector<float> vertices;
  std::vector<unsigned int> indices;
  unsigned int numVerts = mesh->mNumVertices;
  bool has_faces = mesh->HasFaces();
  bool has_normals = mesh->HasNormals();
  bool has_uvs = mesh->HasTextureCoords(0);
  bool has_vertex_colors = mesh->HasVertexColors(0);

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
  if (mesh->HasVertexColors(0)) {
    for (unsigned int i{}; i < numVerts; ++i) {
      auto& color = mesh->mColors[0][i];
      vertices.emplace_back(color.r);
      vertices.emplace_back(color.g);
      vertices.emplace_back(color.b);
      vertices.emplace_back(color.a);
    }
  }

  for (unsigned int faceIndex{}; faceIndex < mesh->mNumFaces; ++faceIndex) {
    auto& face = mesh->mFaces[faceIndex];
    for (unsigned int i{}; i < 3; ++i) {
      indices.emplace_back(face.mIndices[i]);
    }
  }

  ui32 lastPointerOffset = 0;
  ui32 vao, vbo, ebo{0};

  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);

  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_STATIC_DRAW);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, (void*)0);
  lastPointerOffset += numVerts * 3;

  if (has_normals) {
    Logger::Debug("Has normals");
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, (void*)(sizeof(float) * lastPointerOffset));
    lastPointerOffset += numVerts * 3;
  }
  if (has_uvs) {
    Logger::Debug("Has uvs");
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, (void*)(sizeof(float) * lastPointerOffset));
    lastPointerOffset += numVerts * 2;
  }
  if (has_vertex_colors) {
    Logger::Debug("Has color");
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(float) * 4, (void*)(sizeof(float) * lastPointerOffset));
    lastPointerOffset += numVerts * 4;
  }

  if (has_faces) {
    Logger::Debug("Num indices {}", indices.size());
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * indices.size(), indices.data(), GL_STATIC_DRAW);
  }

  auto& m = meshes.emplace_back();
  m.vao = vao;
  m.vbo = vbo;
  m.ebo = ebo;
  m.num_vertices = numVerts;
  m.num_indices = indices.size();
  m.has_faces = has_faces;
  m.has_normals = has_normals;
  m.has_uvs = has_uvs;
  m.has_vertex_colors = has_vertex_colors;
}

auto Model::Render() const -> void {
  for (const auto& mesh : meshes) {
    if (mesh.vao == 0) throw Exception("Vao model is invalid");
    glBindVertexArray(mesh.vao);
    if (mesh.has_faces) {
      glDrawElements(GL_TRIANGLES, mesh.num_indices, GL_UNSIGNED_INT, 0);
    } else {
      glDrawArrays(GL_TRIANGLES, 0, mesh.num_vertices);
    }
  }
}

} // namespace rona
