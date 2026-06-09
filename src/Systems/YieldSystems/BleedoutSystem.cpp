#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Config/Settings.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanUpSystem.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Yield {
  void EnterBleedout(RE::Actor* actor) {
    if (!actor) return;

    logger::info("Entered Bleedout State.");

    auto* state = Registry::RuntimeCache::GetOrCreateActorState(actor);
    if (!state) return;

    state->yieldState = YieldState::Bleedout;

    actor->NotifyAnimationGraph("BleedoutStart");

    // Block combat actions during bleedout
    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.set(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.set(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.set(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    flags.set(RE::Actor::BOOL_FLAGS::kCastingDisabled);

    // Stop combat instantly
    actor->InitiateDoNothingPackage();
    Combat::StopCombat(actor);

    // [TODO] Not working => Make summoned actors non-hostile when their master yields
    // Combat::PacifyOwnedMinions(actor);

    CleanUp::UIElements(actor, true);

    actor->EvaluatePackage(true, true);

    // Register first timer to switch states (bleedout -> getup)
    auto now = Utils::GameTime::Now();
    state->stateStartTime = now;
    state->nextStateTime = now + SG::Config::Settings::Get().flushCombatDelay;

    state->nextUpdateTime = state->nextStateTime;
  }
}
