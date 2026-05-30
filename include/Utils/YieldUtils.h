#pragma once

#include "Data/YieldType.h"

namespace RE {
  class Actor;
}

namespace SG::Utils::YieldUtils {
  bool IsYielded(RE::Actor* actor);
  bool IsYieldedGuard(RE::Actor* actor);
  bool IsYieldedState(YieldState state);
  bool IsPlayerOrFollower(RE::Actor* actor);
}
