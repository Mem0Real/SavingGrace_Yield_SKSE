#pragma once

#include "Data/YieldType.h"

#include <cstdint>

namespace SG
{
  struct ActorState {
    YieldState actorState{ YieldState::None };

    std::uint32_t postYieldHits{ 0 };

    float yieldTimestamp{ 0.0f };

    uint32_t aliasIndex = UINT32_MAX;

    float stateStartTime{ 0.0f };
  };
}
