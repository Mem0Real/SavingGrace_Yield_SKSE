#pragma once

#include "Data/YieldType.h"

#include <cstdint>

namespace SG
{
  struct ActorState {
    YieldState actorState { YieldState::None };

    std::uint32_t postYieldHits { 0 };

    uint32_t aliasIndex = UINT32_MAX;

    float fleeStartTime { 0.0f };
    float nextStateGameTime { 0.0f };
    float stateStartTime { 0.0f };

    int fleeChaseTicks;

    bool bleedoutStarted { false };
  };
}
