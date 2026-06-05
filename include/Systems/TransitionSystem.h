#pragma once

#include "Data/ActorState.h"

namespace RE {
  class Actor;
}

namespace SG::Systems::Transition {
  void Update(RE::Actor* actor, ActorState& state);
}
