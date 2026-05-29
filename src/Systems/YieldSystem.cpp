#include "pch.h"

#include "Systems/YieldSystem.h"

#include "AI/ActorFilter.h"
#include "Forms/FormLocator.h"
#include "Registry/RuntimeCache.h"

#include "Systems/AliasSystem.h"
#include "Systems/CombatSystem.h"
#include "Systems/DelaySystem.h"
#include "Systems/PackageSystem.h"
#include "Systems/StateSystem.h"

namespace SG::Systems::Yield {

  bool CanYield(RE::Actor* actor) {
    return actor && AI::IsValidActor(actor) && AI::IsHumanoid(actor);
  }

  bool HasYielded(RE::Actor* actor) {
    if (!actor) return false;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return false;

    return state->actorState != YieldState::None;
  }

  void Reset(RE::Actor* actor) {
    if (!actor) return;
    Registry::RuntimeCache::RemoveActorState(actor);
  }

  void EnterBleedout(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    // actor->SetActivationBlocked(true);
    actor->NotifyAnimationGraph("BleedoutStart");

    // Ghost Flash
    // actor->GetActorRuntimeData().boolBits.set(RE::Actor::BOOL_BITS::kGhost);
    // actor->SetObjectFlag(RE::TESObjectREFR::RecordFlags::kGhost, true);

    Systems::Alias::Assign(actor);
    Systems::Combat::StopCombat(actor);
    Systems::State::Set(actor, YieldState::Bleedout);

    state->nextStateGameTime = RE::Calendar::GetSingleton()->GetHoursPassed() + (6.0f / 360.0f);

    // Turn nearby npcs non-hostile
    Delay::DelayedCall(actor, 0.5f / 3600.0f, [](RE::Actor* target) {
      Combat::FlushNearbyCombat(target);

      // target->GetActorRuntimeData().boolBits.reset(RE::Actor::BOOL_BITS::kGhost);
      // actor->SetObjectFlag(RE::TESObjectREFR::RecordFlags::kGhost, false);
      target->EvaluatePackage(true);
    });

    actor->EvaluatePackage(true);
  }

  void EnterFlee(RE::Actor* actor) {
    if (!actor) return;

    actor->NotifyAnimationGraph("BleedoutStop");

    Systems::State::Set(actor, YieldState::Flee);

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->fleeStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();

    actor->EvaluatePackage(true);
  }

  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    Systems::State::Set(actor, YieldState::Cower);

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->cowerStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();
    state->playerInteracted = false;

    actor->EvaluatePackage(true);
  }

  void EnterRecovery(RE::Actor* actor) {
    if (!actor) return;

    // actor->SetActivationBlocked(false);
    // actor->NotifyAnimationGraph("IdleDefaultActorState");

    Systems::State::Set(actor, YieldState::Recover);

    actor->EvaluatePackage(true);
  }

  void EnterLastStand(RE::Actor* actor) {
    if (!actor) return;

    // actor->SetActivationBlocked(false);

    Systems::Alias::Release(actor);   // CAREFUL!!
    Systems::Combat::StartCombat(actor);

    Systems::State::Set(actor, YieldState::LastStand);
    Systems::State::Unset(actor);

    actor->EvaluatePackage(true);
  }

  void StopYield(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    actor->SetActivationBlocked(false);

    Systems::State::Unset(actor);
  }
}
