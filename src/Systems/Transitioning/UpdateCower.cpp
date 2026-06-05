#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"

namespace SG::Systems::Yield {
  void UpdateCower(RE::Actor* actor, ActorState& state, float now) {
    if (now < state.nextStateTime) return;

    EnterRecover(actor);
  }
}
