#include "pch.h"

#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Util/GameTime.h"

namespace SG::Systems::Combat {
  void StopCombat(RE::Actor* actor) {
    if (!actor) return;

    actor->StopCombat();
    actor->StopAlarmOnActor();

    actor->EvaluatePackage();
  }
}
