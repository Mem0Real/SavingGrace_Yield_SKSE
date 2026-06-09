#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Systems/CombatSystem.h"

namespace SG::Systems::Yield {
  void UpdateGetUp(RE::Actor* actor, ActorState& state, float now) {
    // if (!actor) return;

    if (now < state.nextStateTime) return;

    // Combat::PacifyOwnedMinions(actor);
    EnterFlee(actor);
  }
}
