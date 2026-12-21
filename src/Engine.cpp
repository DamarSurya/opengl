#include "Engine.hpp"

#include "error/Exception.hpp"
#include "error/GLFW_Error.hpp"

namespace rona {
class Engine::Impl {
public:
  Window window;
};

auto Engine::Create(const WindowConfig& window_config) -> Engine {
  return Engine(window_config);
}

Engine::~Engine() {
  this->Destroy();
}
auto Engine::Destroy() -> void {
  if (this->_impl == nullptr)
    return;
  Logger::Debug("Engine::Destroy(): Destroying engine...");
  this->_impl->window.Destroy();
  glfwTerminate();
  _impl.reset();
  Logger::Debug("Engine::Destroy(): Engine destroyed.");
}

auto Engine::Run() -> void {
  auto window_handle = static_cast<GLFWwindow*>(this->_impl->window.GetHandle());

  while (!glfwWindowShouldClose(window_handle)) {
    glfwPollEvents();

    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0, 0, 0, 1);

    glfwSwapBuffers(window_handle);
  }
}

auto Engine::GetWindow() const noexcept -> const Window* { return &this->_impl->window; }

Engine::Engine(Engine&& rhs) {
  this->Destroy();
  _impl = std::move(rhs._impl);
}
auto Engine::operator=(Engine&& rhs) -> Engine& {
  this->Destroy();
  _impl = std::move(rhs._impl);
  return *this;
}

Engine::Engine(const WindowConfig& window_config) {

  if (!glfwInit())
    throw Exception(GetGLFWError());

  this->_impl = std::make_unique<Impl>();
  try {
    this->_impl->window = CreateWindow(window_config);
  } catch (const std::exception& e) {
    glfwTerminate();
    throw Exception(GetGLFWError());
  }
  glfwMakeContextCurrent(static_cast<GLFWwindow*>(this->_impl->window.GetHandle()));

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    throw Exception("Failed to load glad.");
  glViewport(0, 0, window_config.width, window_config.height);
};
auto CreateEngine(const WindowConfig& window_config) -> Engine {
  return Engine::Create(window_config);
}

} // namespace rona
