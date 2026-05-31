#pragma once

#include "Data/YieldType.h"

namespace RE {
  class Actor;
}

namespace SG::Utils::YieldUtils {
  bool IsYieldedState(YieldState state);
  // bool IsYielded(RE::Actor* actor);
  // bool IsYieldedGuard(RE::Actor* actor);
}
