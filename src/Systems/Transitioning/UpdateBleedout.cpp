#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Data/SharedData.h"
#include "Data/YieldType.h"
#include "Systems/CombatSystem.h"

namespace SG::Systems::Yield {
  void UpdateBleedout(RE::Actor* actor, ActorState& state, float now) {
    if (!actor) return;
    logger::info(
        "Owner combat={} controller={}",
        actor->IsInCombat(),
        actor->GetActorRuntimeData().combatController != nullptr
    );

    if (!state.combatFlushed && now >= state.nextStateTime) {
      Combat::FlushNearbyCombat(actor);

      state.combatFlushed = true;

      state.nextStateTime = now + YieldData::k_bleedoutDuration;
      state.nextUpdateTime = state.nextStateTime;

      return;
    }

    if (now < state.nextStateTime) return;

    GetUp(actor);
  }
}
