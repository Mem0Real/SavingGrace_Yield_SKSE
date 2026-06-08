#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"

namespace SG::Systems::Yield {
  void UpdateGetUp(RE::Actor* actor, ActorState& state, float now) {
    if (!actor) return;

    if (now < state.nextStateTime) return;

    EnterFlee(actor);
  }
}
