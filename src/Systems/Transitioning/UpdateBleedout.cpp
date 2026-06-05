#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Data/YieldType.h"
#include "Systems/CombatSystem.h"

namespace SG::Systems::Yield {
  void UpdateBleedout(RE::Actor* actor, ActorState& state, float now)
  {
    // if (!state.combatFlushed && now >= state.flushCombatTime) {
    //   Combat::FlushNearbyCombat(actor);

    //   state.combatFlushed = true;
    //   state.nextUpdateTime = state.nextStateTime;
    //   return;
    // }

    if (now < state.nextStateTime) return;

    GetUp(actor);
  }
}
