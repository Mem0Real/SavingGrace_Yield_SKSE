#include "pch.h"

#include "Systems/YieldAltSystem.h"

#include "AI/ActorFilter.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanupSystem.h"
#include "Systems/DelaySystem.h"

namespace SG::Systems::YieldAlt {
  void EnterBleedout(RE::Actor* actor) {
    if (!actor) return;

    logger::info("EnterBleedout");

    actor->NotifyAnimationGraph("BleedoutStart");

    auto& flags = actor->GetActorRuntimeData().boolFlags;

    flags.set(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.set(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.set(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    flags.set(RE::Actor::BOOL_FLAGS::kCastingDisabled);

    actor->InitiateDoNothingPackage();

    auto* state = Registry::RuntimeCache::GetOrCreateActorState(actor);
    if (!state) return;

    state->actorState = YieldState::Bleedout;

    Systems::Combat::StopCombat(actor);

    // TODO Add CombatSuppress here.

    state->nextStateGameTime = RE::Calendar::GetSingleton()->GetHoursPassed() + (6.0f / 360.0f);
  }

  // void EnterFlee(RE::Actor* actor) {
  //   if (!actor) return;

  //   logger::info("EnterFlee");

  //   actor->NotifyAnimationGraph("BleedoutStop");

  //   auto& flags = actor->GetActorRuntimeData().boolFlags;

  //   flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
  //   flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);

  //   auto* state = Registry::RuntimeCache::FindActorState(actor);
  //   if (!state) return;

  //   state->actorState = YieldState::Flee;

  //   auto* player = RE::PlayerCharacter::GetSingleton();

  //   actor->InitiateFlee(
  //     player,        // a_fleeRef: flee FROM player
  //     false,         // a_runOnce: false so they keep fleeing
  //     true,          // a_knows: they know about the threat
  //     false,         // a_combatMode: not while in combat
  //     nullptr,       // a_cell: auto-detect
  //     nullptr,       // a_ref: auto-detect
  //     500.0f,        // a_fleeFromDist
  //     500.0f       // a_fleeToDist: flee far away
  //   );

  //   // Initiialize flee timer like before
  //   state->fleeStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();
  // }

  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    logger::info("EnterCower");

    actor->NotifyAnimationGraph("BleedoutStop");

    Delay::DelayedCall(actor, 4.5f, [](RE::Actor* actor) {
      if (!actor) return;

      logger::info("Start cowering");
      actor->NotifyAnimationGraph("IdleCowering");

      actor->EvaluatePackage(true);
    });

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->actorState = YieldState::Cower;

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.set(RE::Actor::BOOL_FLAGS::kMovementBlocked);

    actor->InitiateDoNothingPackage();

    state->cowerStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();
  }

  void EnterRecover(RE::Actor* actor) {
    if (!actor) return;

    logger::info("EnterRecover");

    actor->NotifyAnimationGraph("IdleDefaultActorState");
    actor->EvaluatePackage(true, true);

    auto& flags = actor->GetActorRuntimeData().boolFlags;

    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
    flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->actorState = YieldState::Recover;
    auto* player = RE::PlayerCharacter::GetSingleton();

    // Delay::DelayedCall(actor, 1.0f, [player](RE::Actor* actor) {
    //   if (!actor | !player) return;

    //   actor->InitiateFlee(
    //     player,        // a_fleeRef: flee FROM player
    //     false,         // a_runOnce: false so they keep fleeing
    //     true,          // a_knows: they know about the threat
    //     false,         // a_combatMode: not while in combat
    //     nullptr,       // a_cell: auto-detect
    //     nullptr,       // a_ref: auto-detect
    //     12000.0f,      // a_fleeFromDist
    //     12000.0f       // a_fleeToDist: flee far away
    //   );

    //   actor->EvaluatePackage(true);
    // });
  }

  // void EnterRecover(RE::Actor* actor) {
  //   if (!actor) return;

  //   auto& flags = actor->GetActorRuntimeData().boolFlags;

  //   flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
  //   flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
  //   flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
  //   flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
  //   flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);

  //   actor->NotifyAnimationGraph("BleedoutStop");

  //   auto* state = Registry::RuntimeCache::FindActorState(actor);
  //   if (!state) return;
  //   state->actorState = YieldState::Recover;

  //   // For Named NPCs
  //   if (actor->GetActorBase()->IsUnique() || actor->IsGuard()) {
  //     actor->SetActivationBlocked(false);
  //     actor->EvaluatePackage(true, true);
  //   }

  //   // For Generic NPCs
  //   auto* player = RE::PlayerCharacter::GetSingleton();
  //   if(!player) return;

  //   // Face away from player & take a step back
  //   auto dir = (actor->GetPosition() - player->GetPosition());
  //   dir.z = 0.f;
  //   dir = dir / dir.Length(); // Normalize

  //   auto behind = player->GetPosition() + (dir * 300.f);

  //   actor->MoveTo(player, 0.f, 0.f, 0.f, true, behind);
  //   actor->EvaluatePackage(true, true);
  // }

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

    actor->NotifyAnimationGraph("IdleDefaultActorState");

    Systems::Combat::StartCombat(actor);

    actor->EvaluatePackage(true, true);
  }

  void StopYield(RE::Actor* actor) {
    logger::info("Stopped yield for {}", actor->GetName());

    if (AI::IsDisposableActor(actor))
      Systems::Cleanup::Actor(actor);

    Systems::Cleanup::Clean(actor);
  }
}
