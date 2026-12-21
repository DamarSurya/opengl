#pragma once
#include <memory>
#include <type_traits>

namespace rona {

class SceneInterface {
public:
  template <typename T, typename... Args>
    requires std::is_base_of_v<SceneInterface, T>
  static auto Create(Args&&... args) -> std::shared_ptr<T> {
    return std::make_unique<T>(std::forward<Args>(args)...);
  }

  virtual ~SceneInterface() {}
  virtual auto InitScene() -> bool { return true; }
  virtual auto Update(double dt) noexcept -> void = 0;
  virtual auto Render() noexcept -> void = 0;

private:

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
