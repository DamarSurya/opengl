#pragma once
#include <chrono>

namespace rona {
class Time {
public:
  class Timer {
  public:
    Timer() = default;
    auto Start() noexcept -> void;
    auto End() noexcept -> double;

  private:
    std::chrono::steady_clock::time_point _start_time;
  };
    
  [[nodiscard]]
  static auto Instance() -> Time&;

  auto GetTime() const noexcept -> double;
  auto GetFrameTime() const noexcept -> double;
  auto GetFPS() const noexcept -> int;
  auto WasInit() const noexcept -> bool;

  Time(Time&& ) = delete;
  Time(const Time& ) = delete;
  auto operator=(Time&& ) = delete;
  auto operator=(const Time& ) = delete;

  
private:
  friend class Engine;
  std::chrono::high_resolution_clock::time_point _time_since_init;
  double _frame_time{1};
  int _fps{1};
  bool _was_init{false};

  auto Init() -> void;
  auto Update(double frame_time, int fps) -> void;

  Time() = default;
};
auto GetTime() noexcept -> double;
auto GetFrameTime() noexcept -> double;
auto GetFPS() noexcept -> int;

} // namespace rona
