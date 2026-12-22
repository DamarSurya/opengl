#include "Time.hpp"
#include <chrono>

namespace rona {

auto Time::Timer::Start() noexcept -> void {
  this->_start_time = std::chrono::steady_clock::now();
}
auto Time::Timer::End() noexcept -> double {
  return std::chrono::duration<double>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - this->_start_time)).count();
}

auto Time::Instance() -> Time& {
  static auto obj = Time();
  return obj;
}
auto Time::GetTime() const noexcept -> double {
  auto dur = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now() - this->_time_since_init);
  return std::chrono::duration<double>(dur).count();
}
auto Time::GetFrameTime() const noexcept -> double {
  return this->_frame_time;
}
auto Time::GetFPS() const noexcept -> int {
  return this->_fps;
}
auto Time::WasInit() const noexcept -> bool { return this->_was_init; }

auto Time::Init() -> void {

  this->_time_since_init = std::chrono::high_resolution_clock::now();
  this->_frame_time = 1.0;
  this->_was_init = true;
}
auto Time::Update(double frame_time, int fps) -> void {
  this->_frame_time = frame_time;
  this->_fps = fps;
}

auto GetTime() noexcept -> double { return Time::Instance().GetTime(); }
auto GetFrameTime() noexcept -> double { return Time::Instance().GetFrameTime(); }
auto GetFPS() noexcept -> int { return Time::Instance().GetFPS(); }
} // namespace rona
