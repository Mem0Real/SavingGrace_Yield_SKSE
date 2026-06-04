#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Data/SharedData.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanupSystem.h"
#include "Systems/CombatSystem.h"
#include "Systems/DelaySystem.h"

namespace SG::Systems::Yield {
  void EnterBleedout(RE::Actor* actor) {
    if (!actor) return;

    logger::info("Entered Bleedout State.");

    auto* state = Registry::RuntimeCache::GetOrCreateActorState(actor);
    if (!state) return;

    state->yieldState = YieldState::Bleedout;
    state->bleedoutHits = 0;
    state->postYieldHits = 0;
    state->playerInteracted = false;

    actor->NotifyAnimationGraph("BleedoutStart");

    // Block combat actions during bleedout
    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.set(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.set(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.set(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    flags.set(RE::Actor::BOOL_FLAGS::kCastingDisabled);

    // Stop combat instantly
    actor->InitiateDoNothingPackage();
    Systems::Combat::StopCombat(actor);

    // Flush nearby attackers after a moment
    Delayed(actor->GetHandle(), YieldData::k_FlushCombatDelay, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;
      Systems::Combat::FlushNearbyCombat(actorPtr);
    });

    // EnterFlee after bleedout timer finishes
    Delayed(actor->GetHandle(), YieldData::k_BleedoutDuration, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;

      auto* st = Registry::RuntimeCache::FindActorState(actorPtr);
      if (!st || st->yieldState != YieldState::Bleedout) return;

      EnterFlee(actorPtr);
    });
  }
}
