#pragma once
#include <memory>
#include <type_traits>

namespace rona {
class Engine;
class Renderer;

class SceneInterface {
public:

  virtual ~SceneInterface() {}
  virtual auto InitScene() -> void { }
  virtual auto Update(double dt) noexcept -> void = 0;
  virtual auto Render(Renderer* renderer) noexcept -> void = 0;

  auto GetEngine() -> Engine*;

private:
  friend Engine;
  Engine* _enginePtr{nullptr};

protected:
  SceneInterface() = default;

  template <typename T, typename... Args>
    requires std::is_base_of_v<SceneInterface, T>
  friend auto CreateScene(Args&&... args) -> std::shared_ptr<T>;
};
template <typename T, typename... Args>
  requires std::is_base_of_v<SceneInterface, T>
inline auto CreateScene(Args&&... args) -> std::shared_ptr<T> {
  return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

} // namespace rona
