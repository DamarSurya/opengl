#include "Engine.hpp"

#include "error/Exception.hpp"
#include "error/GLFW_Error.hpp"

#include "resource/ResourceManager.hpp"
#include "resource/Loader_Model.hpp"
#include "resource/Loader_ShaderProgram.hpp"
#include "resource/BasicResource.hpp"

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
  ResourceManager::Instance().Destroy();
  this->_impl.reset();
  Logger::Debug("Engine::Destroy(): Engine destroyed.");
}

auto Engine::Run() -> void {
  if (_current_scene == nullptr)
    throw Exception("Engine::Run(): Failed to run, scene is not set.");
  if (!Time::Instance().WasInit())
    throw Exception("Engine::Run(): Time have not been initialized.");
  if (!Event::Instance().WasInit()) 
    throw Exception("Engine::Run(): Event handle have not been initialized.");
  auto window_handle = static_cast<GLFWwindow*>(this->_impl->window.GetHandle());
  auto& event = Event::Instance();
  auto& dispatcher = EventDispatcher::Instance();

  double currentFrameTime{1.0};
  double lastFPSTime = GetTime();
  int fps{1};
  int fpsCounter{0};
  while (!this->_killed && !glfwWindowShouldClose(window_handle)) {
    double startFrameTime = GetTime();
    {
      event.PollEvents();
      dispatcher.Process();
      if (event.IsKeyPressed(this->_exit_key)) this->Kill();

      this->_current_scene->Update(0);
      this->_current_scene->Render(&renderer);
      renderer.Process();
    }
    double endFrameTime = GetTime();

    currentFrameTime = endFrameTime - startFrameTime;

    if (_fps_limit > 0 && currentFrameTime < this->_target_frame_time) {
      std::this_thread::sleep_for(std::chrono::duration<double, std::milli>(this->_target_frame_time - currentFrameTime));
    }

    ++fpsCounter;
    if (GetTime() - lastFPSTime > 1.0) {
      fps = std::exchange(fpsCounter, 0);
      lastFPSTime = GetTime();
    }
    Time::Instance().Update(currentFrameTime, fps);

    glfwSwapBuffers(window_handle);
  }
}
auto Engine::SetScene(SceneInterface* scene) -> void {
  if (scene->_enginePtr == nullptr) {
    scene->_enginePtr = this;
    try {
      scene->InitScene();
    } catch (const std::exception& e) {
      Logger::Critical(e.what());
      throw;
    }
    this->_current_scene = scene;
  }
}
auto Engine::SetFPSLimit(int fps_limit) -> void { 
  this->_fps_limit = fps_limit; 
  this->_target_frame_time = 1000.0 / fps_limit;
}
auto Engine::SetExitKey(int key) -> void {
  _exit_key = key;
}
auto Engine::Kill() -> void {
  _killed = true;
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
    Time::Instance().Init();
  } catch (const std::exception& e) {
    glfwTerminate();
    throw Exception(GetGLFWError());
  }
  glfwMakeContextCurrent(static_cast<GLFWwindow*>(this->_impl->window.GetHandle()));

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    throw Exception("Failed to load glad.");
  glViewport(0, 0, window_config.width, window_config.height);
  
  Event::Instance().Init(&this->_impl->window);

  GetResourceManager().RegisterResource<ShaderProgram>(std::make_unique<Loader_ShaderProgram>());
  GetResourceManager().RegisterResource<Model>(std::make_unique<Loader_Model>());

  BasicResource::Instance();

  renderer.Init();


};
auto CreateEngine(const WindowConfig& window_config) -> Engine {
  return Engine::Create(window_config);
}

} // namespace rona
