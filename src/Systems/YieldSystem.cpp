#include "pch.h"

#include "Systems/YieldSystem.h"

#include "AI/ActorFilter.h"
#include "Forms/FormLocator.h"
#include "Registry/RuntimeCache.h"

#include "Systems/AliasSystem.h"
#include "Systems/CombatSystem.h"
#include "Systems/FactionSystem.h"
#include "Systems/PackageSystem.h"
#include "Systems/StateSystem.h"

namespace SG::Systems::Yield {

  bool CanYield(RE::Actor* actor) {
    if (!actor) return false;

    if (!AI::IsValidActor(actor) || !AI::IsHumanoid(actor))
      return false;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return false;

    return state->actorState == YieldState::None;
  }

  bool IsYielding(RE::Actor* actor) {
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

    logger::info("{} entered Bleedout state.", actor->GetName());

    Systems::Alias::Assign(actor);
    Systems::Combat::StopCombat(actor);
    Systems::State::Set(actor, YieldState::Bleedout);

    state->nextStateTime = RE::Calendar::GetSingleton()->GetHoursPassed() + 0.003f;

    actor->SetLifeState(RE::ACTOR_LIFE_STATE::kBleedout);
    actor->NotifyAnimationGraph("BleedOutStart");

    actor->EvaluatePackage(true);
  }

  void EnterFlee(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    logger::info("{} entered Flee state.", actor->GetName());

    Systems::State::Set(actor, YieldState::Flee);

    state->nextStateTime = FLT_MAX;
  }

  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    logger::info("{} entered Cower state.", actor->GetName());

    Systems::State::Set(actor, YieldState::Cower);
  }

  void EnterRecovery(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    logger::info("{} entered Recovery state.", actor->GetName());

    Systems::State::Set(actor, YieldState::Recover);
  }

  void EnterLastStand(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    Systems::Alias::Release(actor);
    Systems::Combat::StartCombat(actor);

    Systems::State::Set(actor, YieldState::LastStand);
    Systems::State::Unset(actor);
  }

  void StopYield(RE::Actor* actor) {
    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    Systems::Faction::Remove(actor, Forms::GetYieldFaction());
  }
}
