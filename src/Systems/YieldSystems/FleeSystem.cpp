#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Data/SharedData.h"
#include "Registry/RuntimeCache.h"
#include "Systems/DelaySystem.h"

namespace SG::Systems::Yield {
  void EnterFlee(RE::Actor* actor) {
    if (!actor) return;

    logger::info("Entered Flee State.");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    // Phase 1: Get yo a$$ up from the ground
    state->yieldState = YieldState::GettingUp;

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);

    actor->NotifyAnimationGraph("BleedoutStop");
    actor->NotifyAnimationGraph("IdleDefaultActorState");
    actor->SetActivationBlocked(true);

    // Phase 2: Calmate calmate.. settle standing animation
    Delayed(actor->GetHandle(), YieldData::k_GettingUpDuration, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;

      auto* st = Registry::RuntimeCache::FindActorState(actorPtr);
      if (!st || st->yieldState != YieldState::GettingUp) return;

      st->yieldState = YieldState::Flee;

      // Build & apply the flee pkg
      auto* player = RE::PlayerCharacter::GetSingleton();

      if (player) {
        YieldData::BuildFleePackage(actorPtr, player);
      }
      else {
        actorPtr->InitiateDoNothingPackage();    // fallback
      }

      actorPtr->EvaluatePackage(true, true);
      logger::info("EnterFlee: EvP done for {}", actorPtr->GetName());

      // Cower after flee duration
      Delayed(actorPtr->GetHandle(), YieldData::k_FleeDuration, [](RE::Actor* actor2) {
        if (!actor2) return;

        auto* st2 = Registry::RuntimeCache::FindActorState(actor2);
        if (!st2|| st2->yieldState != YieldState::Flee) return;

        actor2->SetActivationBlocked(false);

        EnterCower(actor2);
      });
  });
  }
}
