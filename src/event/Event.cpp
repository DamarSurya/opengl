#include "Event.hpp"
#include "core/Window.hpp"
namespace rona {

auto Event::Init(const Window* window) -> void {
  auto window_handle = static_cast<GLFWwindow*>(window->GetHandle());
  glfwSetKeyCallback(window_handle, OnKey);
}
auto Event::PollEvents() -> void {


}


auto Event::OnKey(GLFWwindow* window, int key, int scancode, int action, int mod) -> void {
  auto& e = Event::Instance();
}

} // namespace rona
