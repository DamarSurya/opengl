#pragma once
#include <exception>
#include <string>
#include <fmt/format.h>

namespace rona {
class Exception : public std::exception {
  std::string msg;
public:
  Exception() = default;
  Exception(const std::string& str) : msg(str) {}
  template <typename... Args>
  Exception(fmt::format_string<Args...> fmt, Args&&... args) : msg(fmt::format(fmt, std::forward<Args>(args)...)) {}
  
  auto what() const noexcept -> const char* override { return msg.c_str(); }
};
} // namespace marga
