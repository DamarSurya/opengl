#pragma once

namespace rona {
enum class ContextProfile : int {
  Compatibility,
  Core,
  ES,
};
class ContextConfig {
public:
  int version_major{0};
  int version_minor{0};
  ContextProfile profile{};

  ContextConfig() = default;
};
} // namespace rona
