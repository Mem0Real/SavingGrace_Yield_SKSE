#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"

namespace SG::Systems::Yield {
  void EnterLastStand(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;
    state->yieldState = YieldState::LastStand;

    // Remove all yield flags
    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
    flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);
    actor->SetActivationBlocked(true);

    actor->NotifyAnimationGraph("BleedoutStop");

    // Re-Enter combat
    Systems::Combat::StartCombat(actor);
    actor->EvaluatePackage(true, true);
  }
}
