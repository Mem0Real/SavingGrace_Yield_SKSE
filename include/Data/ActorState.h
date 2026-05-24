#pragma once

#include "Data/YieldType.h"

#include <cstdint>

namespace SG
{
  struct ActorState {
    YieldState actorState{ YieldState::None };

    bool yielding{ false };
    bool escaping{ false };
    bool lastStand{ false };

    std::uint32_t postYieldHits{ 0 };

    float yieldTimestamp{ 0.0f };

    float suppressUntil { 0.0f };

    float originalAggression{ 1.0f };
  };
}
