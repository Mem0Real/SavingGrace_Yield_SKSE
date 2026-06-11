#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Config/Settings.h"
#include "Data/YieldType.h"
#include "Systems/CombatSystem.h"

namespace SG::Systems::Yield {
  void UpdateBleedout(RE::Actor* actor, ActorState& state, float now) {
    if (!actor) return;

    if (!state.combatFlushed && now >= state.nextStateTime) {
      Combat::FlushNearbyCombat(actor);

      state.combatFlushed = true;

      state.nextStateTime = now + SG::Config::Settings::Get().GetBleedoutDuration();
      state.nextUpdateTime = state.nextStateTime;

      return;
    }

    if (now < state.nextStateTime) return;

    GetUp(actor);
  }
}
