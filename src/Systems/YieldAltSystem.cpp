#include "pch.h"

#include "Systems/YieldAltSystem.h"

#include "AI/ActorFilter.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanupSystem.h"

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

  void EnterFlee(RE::Actor* actor) {
    if (!actor) return;

    logger::info("EnterFlee");

    actor->NotifyAnimationGraph("BleedoutStop");

    auto& flags = actor->GetActorRuntimeData().boolFlags;

    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->actorState = YieldState::Flee;

    auto* player = RE::PlayerCharacter::GetSingleton();

    actor->InitiateFlee(
      player,        // a_fleeRef: flee FROM player
      false,         // a_runOnce: false so they keep fleeing
      true,          // a_knows: they know about the threat
      false,         // a_combatMode: not while in combat
      nullptr,       // a_cell: auto-detect
      nullptr,       // a_ref: auto-detect
      800.0f,        // a_fleeFromDist
      10000.0f       // a_fleeToDist: flee far away
    );

    // Initiialize flee timer like before
    state->fleeStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();
  }

  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    logger::info("EnterCower");
    actor->NotifyAnimationGraph("IdleCowering");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->actorState = YieldState::Cower;

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    // flags.set(RE::Actor::BOOL_FLAGS::kMovementBlocked);

    actor->InitiateDoNothingPackage();

    state->cowerStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();

    actor->EvaluatePackage(true);
  }

  void EnterRecover(RE::Actor* actor) {
    if (!actor) return;

    logger::info("EnterRecover");

    auto& flags = actor->GetActorRuntimeData().boolFlags;

    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    // flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
    // flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    // flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->actorState = YieldState::Recover;

    auto* player = RE::PlayerCharacter::GetSingleton();

    actor->InitiateFlee(
      player,        // a_fleeRef: flee FROM player
      false,         // a_runOnce: false so they keep fleeing
      true,          // a_knows: they know about the threat
      false,         // a_combatMode: not while in combat
      nullptr,       // a_cell: auto-detect
      nullptr,       // a_ref: auto-detect
      15000.0f,      // a_fleeFromDist
      30000.0f       // a_fleeToDist: flee far away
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
