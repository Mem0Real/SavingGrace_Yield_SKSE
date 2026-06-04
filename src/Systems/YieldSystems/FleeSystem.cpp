#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Data/SharedData.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanupSystem.h"
#include "Systems/DelaySystem.h"
#include "Systems/YieldPackage.h"

namespace SG::Systems::Yield {
  void EnterFlee(RE::Actor* actor) {
    if (!actor) return;

    logger::info("Entered Flee State.");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    // Phase 1: Get up from the ground
    state->yieldState = YieldState::GettingUp;

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);

    Systems::Cleanup::Animation(actor);

    // Phase 2: Wait for bleedout -> standing transition before swapping package to flee
    Delayed(actor->GetHandle(), YieldData::k_GettingUpDuration, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;

      auto* st = Registry::RuntimeCache::FindActorState(actorPtr);
      if (!st || st->yieldState != YieldState::GettingUp) return;

      st->yieldState = YieldState::Flee;

      // Build & apply the flee pkg
      auto* player = RE::PlayerCharacter::GetSingleton();

      if (player) YieldPackage::InjectFleePackage(actorPtr, player);
      else actorPtr->InitiateDoNothingPackage();    // fallback

      actorPtr->EvaluatePackage(true, true);

      // Officially in flee state: Next start the timer for cower
      Delayed(actorPtr->GetHandle(), YieldData::k_FleeDuration, [](RE::Actor* actor2) {
        if (!actor2) return;

        auto* st2 = Registry::RuntimeCache::FindActorState(actor2);
        if (!st2|| st2->yieldState != YieldState::Flee) return;

        EnterCower(actor2);
      });
  });
  }
}
