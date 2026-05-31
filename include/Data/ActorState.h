#pragma once

#include "Data/YieldType.h"

#include <cstdint>

namespace SG
{
  struct ActorState {
    YieldState actorState { YieldState::None };

    std::uint8_t postYieldHits { 0 };
    std::uint8_t fleeChaseTicks { 0 };

    uint32_t aliasIndex = UINT32_MAX;

    float nextStateGameTime { 0.0f }; // Bleedout
    float fleeStartTime { 0.0f }; // Flee
    float cowerStartTime { 0.0f }; // Cower

    bool playerInteracted { false };
  };
}
