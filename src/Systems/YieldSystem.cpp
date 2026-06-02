#include "pch.h"

#include "Systems/YieldSystem.h"

#include "AI/ActorFilter.h"
#include "Data/YieldType.h"
#include "Events/AnimationEventHandler.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanupSystem.h"
#include "Systems/DelaySystem.h"

namespace SG::Systems {
  namespace Yield {
    void EnterBleedout(RE::Actor* actor) {
      if (!actor) return;

      logger::info("EnterBleedout");

      actor->NotifyAnimationGraph("BleedoutStart");

      auto& flags = actor->GetActorRuntimeData().boolFlags;

      // flags.set(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
      flags.set(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
      flags.set(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
      flags.set(RE::Actor::BOOL_FLAGS::kCastingDisabled);

      actor->InitiateDoNothingPackage();
      actor->AddAnimationGraphEventSink(Events::AnimationEventHandler::GetSingleton());   // Register sink

      auto* state = Registry::RuntimeCache::GetOrCreateActorState(actor);
      state->actorState = YieldState::Bleedout;

      // Combat Suppression
      Combat::StopCombat(actor);

      Delayed(0.5f, [handle = actor->GetHandle()]() {
        auto* actor = handle.get().get();
        if (!actor) return;

        Combat::FlushNearbyCombat(actor);
      });
    }

    void EnterCower(RE::Actor* actor) {
      if (!actor) return;

      logger::info("EnterCower");

      actor->NotifyAnimationGraph("IdleForceDefaultState");

      auto& flags = actor->GetActorRuntimeData().boolFlags;
      flags.set(RE::Actor::BOOL_FLAGS::kMovementBlocked);

      actor->InitiateDoNothingPackage();

      auto* state = Registry::RuntimeCache::FindActorState(actor);
      if (!state) return;

      state->actorState = YieldState::Cower;
      // state->cowerStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();

      // Fires once 30 secs reached, if player hasn't interacted the npc goes to recover
      Delayed(30.f, [handle = actor->GetHandle()]() {
        auto* actor = handle.get().get();
        if (!actor) return;

        auto* state = Registry::RuntimeCache::FindActorState(actor);

        if (!state || state->actorState != YieldState::Cower)
          return;

        if (state->playerInteracted) return;

        EnterRecover(actor);
      });
    }

    // void EnterRecover(RE::Actor* actor) {
    //   if (!actor) return;

    //   logger::info("EnterRecover");

    //   actor->NotifyAnimationGraph("IdleDefaultActorState");

    //   auto& flags = actor->GetActorRuntimeData().boolFlags;
    //   flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    //   flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    //   flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
    //   flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    //   flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);

    //   auto* state = Registry::RuntimeCache::FindActorState(actor);
    //   if (!state) return;

    //   state->actorState = YieldState::Recover;
    //   auto* player = RE::PlayerCharacter::GetSingleton();

    //   Delay::DelayedCall(actor, 3.0f, [player](RE::Actor* actor) {
    //     if (!actor || !player) return;

    //     actor->InitiateFlee(
    //       player,        // a_fleeRef: flee FROM player
    //       false,         // a_runOnce: false so they keep fleeing
    //       true,          // a_knows: they know about the threat
    //       false,         // a_combatMode: not while in combat
    //       nullptr,       // a_cell: auto-detect
    //       nullptr,       // a_ref: auto-detect
    //       12000.0f,      // a_fleeFromDist
    //       12000.0f       // a_fleeToDist: flee far away
    //     );

    //     actor->EvaluatePackage(true);
    //   });
    // }

    void EnterRecover(RE::Actor* actor) {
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
      state->actorState = YieldState::Recover;

      // For Named NPCs/ Guards: resume normal life
      if (actor->GetActorBase()->IsUnique() || actor->IsGuard()) {
        actor->SetActivationBlocked(false);
        actor->EvaluatePackage(true, true);
      }

      // For Generic NPCs
      actor->EvaluatePackage(true, true);
      actor->InitiateDoNothingPackage();    // Prevent wandering while flee takes effect

      auto* player = RE::PlayerCharacter::GetSingleton();
      if(!player) return;


      actor->InitiateFlee(
        player,        // a_fleeRef: flee FROM player
        false,         // a_runOnce: false so they keep fleeing
        true,          // a_knows: they know about the threat
        false,         // a_combatMode: not while in combat
        nullptr,       // a_cell: auto-detect
        nullptr,       // a_ref: auto-detect
        12000.0f,      // a_fleeFromDist
        12000.0f       // a_fleeToDist: flee far away
      );

      actor->EvaluatePackage(true);
    }

    void EnterLastStand(RE::Actor* actor) {
      if (!actor) return;

      auto* state = Registry::RuntimeCache::FindActorState(actor);
      if (!state) return;

      state->actorState = YieldState::LastStand;

      auto& flags = actor->GetActorRuntimeData().boolFlags;

      flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
      flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
      flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
      flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
      flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);

      actor->NotifyAnimationGraph("BleedoutStop");

      Combat::StartCombat(actor);
      actor->EvaluatePackage(true, true);
    }

    void StopYield(RE::Actor* actor) {
      logger::info("Stopped yield for {}", actor->GetName());

      // if (AI::IsDisposableActor(actor))
      //   Combat::Cleanup::Actor(actor);

      Cleanup::Clean(actor);
    }
  }
}
