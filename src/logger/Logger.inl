#include "Logger.hpp"

namespace rona::Logger {

using namespace spdlog::level;


inline auto SetLevel(spdlog::level::level_enum lvl) {
  spdlog::set_level(lvl);
}

template <typename T>
inline auto Log(spdlog::level::level_enum lvl, const T& msg) -> void {
  spdlog::log(lvl, msg);
}
template <typename... Args>
inline auto Log(spdlog::level::level_enum lvl, spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  spdlog::log(lvl, fmt, std::forward<Args>(args)...);
}

template <typename T>
inline auto Debug(const T& msg) -> void { 
  Log(spdlog::level::debug, msg);
}
template <typename... Args>
inline auto Debug(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  Log(spdlog::level::debug, fmt, std::forward<Args>(args)...);
}

template <typename T>
inline auto Info(const T& msg) -> void {
  Log(spdlog::level::info, msg);
}
template <typename... Args>
inline auto Info(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  Log(spdlog::level::info, fmt, std::forward<Args>(args)...);
}

template <typename T>
inline auto Warn(const T& msg) -> void {
  Log(spdlog::level::warn, msg);
}
template <typename... Args>
inline auto Warn(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  Log(spdlog::level::warn, fmt, std::forward<Args>(args)...);
}

template <typename T>
inline auto Error(const T& msg) -> void {
  Log(spdlog::level::err, msg);
}
template <typename... Args>
inline auto Error(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  Log(spdlog::level::err, fmt, std::forward<Args>(args)...);
}

template <typename T>
inline auto Critical(const T& msg) -> void {
  Log(spdlog::level::critical, msg);
}
template <typename... Args>
inline auto Critical(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  Log(spdlog::level::critical, fmt, std::forward<Args>(args)...);
}


}
