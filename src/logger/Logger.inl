#include "Logger.hpp"

namespace Logger {
template <typename T>
inline auto Log(spdlog::level::level_enum lvl, const T& v) -> void {
  spdlog::log(lvl, v);
}
template <typename... Args>
inline auto Log(spdlog::level::level_enum lvl, spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  spdlog::log(lvl, fmt, std::forward<Args>(args)...);
}
template <typename T>
inline auto Debug(const T& v) -> void {
  spdlog::debug(v);
}
template <typename... Args>
inline auto Debug(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  spdlog::debug(fmt, std::forward<Args>(args)...);
}
template <typename T>
inline auto Warn(const T& v) -> void {
  spdlog::warn(v);
}
template <typename... Args>
inline auto Warn(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  spdlog::warn(fmt, std::forward<Args>(args)...);
}
template <typename T>
inline auto Info(const T& v) -> void {
  spdlog::info(v);
}
template <typename... Args>
inline auto Info(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  spdlog::info(fmt, std::forward<Args>(args)...);
}
template <typename T>
inline auto Error(const T& v) -> void {
  spdlog::error(v);
}
template <typename... Args>
inline auto Error(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  spdlog::error(fmt, std::forward<Args>(args)...);
}
template <typename T>
inline auto Critical(const T& v) -> void {
  spdlog::critical(v);
}
template <typename... Args>
inline auto Critical(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void {
  spdlog::critical(fmt, std::forward<Args>(args)...);
}

} // namespace Logger
