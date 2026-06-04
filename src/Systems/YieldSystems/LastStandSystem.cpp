#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanupSystem.h"

namespace SG::Systems::Yield {
  void EnterLastStand(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->yieldState = YieldState::LastStand;

    Systems::Cleanup::Animation(actor);
    Systems::Cleanup::Flags(actor);
    Systems::Cleanup::UIElements(actor);
    Systems::Combat::StartCombat(actor);

    actor->EvaluatePackage(true, true);
  }
}
