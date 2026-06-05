#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanUpSystem.h"

namespace SG::Systems::Yield {
  void EnterLastStand(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->yieldState = YieldState::LastStand;

    CleanUp::Animation(actor);
    CleanUp::Flags(actor);
    CleanUp::UIElements(actor);
    Combat::StartCombat(actor);

    actor->EvaluatePackage(true, true);
  }
}
