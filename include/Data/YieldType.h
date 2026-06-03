#pragma once

#include <cstdint>

namespace SG {
  enum class YieldState : std::uint8_t {
    None,
    Bleedout,
    GettingUp,
    Flee,
    Cower,
    Recover,
    LastStand,
    Finished
  };
}
