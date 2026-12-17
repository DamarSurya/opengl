#pragma once
#include <spdlog/spdlog.h>

namespace rona::Logger {

auto SetLevel(spdlog::level::level_enum lvl);

template <typename T>
auto Log(spdlog::level::level_enum lvl, const T& msg) -> void;
template <typename... Args>
auto Log(spdlog::level::level_enum lvl, spdlog::format_string_t<Args...> fmt, Args&&... args) -> void;

template <typename T>
auto Debug(const T& msg) -> void;
template <typename... Args>
auto Debug(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void;

template <typename T>
auto Info(const T& msg) -> void;
template <typename... Args>
auto Info(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void;

template <typename T>
auto Warn(const T& msg) -> void;
template <typename... Args>
auto Warn(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void;

template <typename T>
auto Error(const T& msg) -> void;
template <typename... Args>
auto Error(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void;

template <typename T>
auto Critical(const T& msg) -> void;
template <typename... Args>
auto Critical(spdlog::format_string_t<Args...> fmt, Args&&... args) -> void;





} // namespace rona::Logger

#include "Logger.inl"
