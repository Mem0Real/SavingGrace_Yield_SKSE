#pragma once

#include "Data/ActorState.h"

namespace RE {
  class Actor;
  class TESFaction;
}

namespace SG {
  enum class YieldState : uint8_t;
}

namespace SG::Systems::Faction {
  void Set(RE::Actor* actor, YieldState state);
  void Unset(RE::Actor* actor, bool dead = false);

  // void ResetStates(RE::Actor* actor);
  // void Update(RE::Actor* actor, ActorState& state);
}
