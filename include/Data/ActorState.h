#pragma once

#include <cstdint>

#include "Data/YieldType.h"

namespace SG {
  struct ActorState {
    YieldState yieldState { YieldState::None };

    float stateStartTime { 0.0f };
    float nextStateTime { 0.0f };
    float flushCombatTime { 0.0f };

    float nextUpdateTime { 0.0f };

    std::uint8_t bleedoutHits { 0 };
    std::uint8_t postYieldHits { 0 };

    bool playerInteracted { false };
    bool combatFlushed { false };

    RecoverPhase recoverPhase;
  };
}
