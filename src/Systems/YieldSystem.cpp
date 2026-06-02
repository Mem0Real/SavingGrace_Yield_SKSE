#include "pch.h"

#include "Systems/YieldSystem.h"

#include "AI/ActorFilter.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanupSystem.h"
#include "Systems/DelaySystem.h"

namespace SG::Systems::Yield {

  void EnterBleedout(RE::Actor* actor) {
    if (!actor) return;

    actor->NotifyAnimationGraph("BleedoutStart");

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.set(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.set(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.set(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    flags.set(RE::Actor::BOOL_FLAGS::kCastingDisabled);

    actor->InitiateDoNothingPackage();

    auto* state = Registry::RuntimeCache::GetOrCreateActorState(actor);
    state->actorState = YieldState::Bleedout;

    Systems::Combat::StopCombat(actor);

    // Flush nearby attackers after a moment
    Delayed(actor->GetHandle(), 0.5f / 360.f, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;
      Systems::Combat::FlushNearbyCombat(actorPtr);
    });

    // Transition to cower after 6 game-seconds
    Delayed(actor->GetHandle(), 6.f / 360.f, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;

      auto* state = Registry::RuntimeCache::FindActorState(actorPtr);
      if (!state || state->actorState != YieldState::Bleedout) return;

      EnterCower(actorPtr);
    });
  }

  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.set(RE::Actor::BOOL_FLAGS::kMovementBlocked);

    actor->NotifyAnimationGraph("BleedoutStop");
    actor->InitiateDoNothingPackage();

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->cowerStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();
    // state->playerInteracted = false;

    // Cower after getting up
    Delayed(actor->GetHandle(), 4.5f / 360.f, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;

      actorPtr->NotifyAnimationGraph("IdleCowering");

      auto* state = Registry::RuntimeCache::FindActorState(actorPtr);

      if (state)
        state->actorState = YieldState::Cower;
    });

    // Abandon timeout: 30 game-seconds without interaction -> recover
    Delayed(actor->GetHandle(), 30.f / 360.f, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;

      auto* state = Registry::RuntimeCache::FindActorState(actorPtr);

      if (!state || state->actorState != YieldState::Cower) return;

      if (state->playerInteracted) return;

      // EnterRecover(actorPtr);
      logger::info("{:08} recovering!", actorPtr->GetFormID());
    });
  }

  void EnterRecover(RE::Actor* actor) {
    if (!actor) return;

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
    flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);

    actor->NotifyAnimationGraph("BleedoutStop");
    actor->NotifyAnimationGraph("IdleDefaultActorState");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;
    state->actorState = YieldState::Recover;

    // Named NPCs / Guards: resume normal life
    if (actor->GetActorBase()->IsUnique() || actor->IsGuard()) {
      actor->SetActivationBlocked(false);
      actor->EvaluatePackage(true, true);
      return;
    }

    // Generic NPCs: reset AI briefly, then flee
    actor->EvaluatePackage(true, true);

    // Brief delay to let the EvaluatePackage settle, then flee
    Delayed(actor->GetHandle(), 1.f / 360.f, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;

      auto* player = RE::PlayerCharacter::GetSingleton();
      if (!player) return;

      actorPtr->InitiateFlee(
        player,          // flee FROM player
        false,           // runOnce: false — keep fleeing
        true,            // knows
        false,           // combatMode: PURE fear, no combat
        nullptr,
        nullptr,
        12000.0f,          // fleeFromDist
        12000.0f          // fleeToDist: reachable in most interior cells
      );
      actorPtr->EvaluatePackage(true);
    });

    // Clean up after ~8 game-seconds (flee should have them well away)
    // [8 SECONDS IS NOT ENOUGH AT ALL TO MAKE THEM DISAPPER]

    // Delayed(actor->GetHandle(), 8.f / 360.f, [](RE::Actor* actorPtr) {
    //   if (!actorPtr) return;

    //   actorPtr->Disable();

    //   auto* state = Registry::RuntimeCache::FindActorState(actorPtr);
    //   if (state)
    //     state->actorState = YieldState::Finished;
    // });
  }

  void EnterLastStand(RE::Actor* actor) {
    if (!actor) return;

    auto& flags = actor->GetActorRuntimeData().boolFlags;

    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
    flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);

    actor->NotifyAnimationGraph("BleedoutStop");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;
    state->actorState = YieldState::LastStand;

    Systems::Combat::StartCombat(actor);
    actor->EvaluatePackage(true, true);
  }

  void StopYield(RE::Actor* actor) {
    if (!actor) return;
    Systems::Cleanup::Clean(actor);
  }
}
