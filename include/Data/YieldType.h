#pragma once

#include <cstdint>

namespace SG {

  enum class YieldState : std::uint8_t {
    None = 0,
    Yielding,
    Escaping,
    LastStand
  };
}
