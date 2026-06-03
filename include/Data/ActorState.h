#pragma once

#include "Data/YieldType.h"
#include <cstdint>

namespace SG {
  struct ActorState {
    YieldState yieldState { YieldState::None };

    std::uint8_t bleedoutHits { 0 };
    std::uint8_t postYieldHits { 0 };
    bool playerInteracted { false };
  };
}
