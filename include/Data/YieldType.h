#pragma once

#include <cstdint>

namespace SG {
  enum class YieldState : std::uint8_t {
    None,
    Bleedout,
    GetUp,
    Flee,
    Cower,
    Recover,
    LastStand,
    Finished
  };

  enum class Intent {
    Spare,
    Confiscate,
    Execute
  };

  enum class RecoverPhase : std::uint8_t {
    CleanUp,
    ThankPlayer,
    Escape,
    Finished
  };
}
