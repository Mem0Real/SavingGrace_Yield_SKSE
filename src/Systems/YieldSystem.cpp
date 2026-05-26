#include "pch.h"

#include "Systems/YieldSystem.h"

#include "AI/ActorFilter.h"
#include "Forms/FormLocator.h"
#include "Registry/RuntimeCache.h"

#include "Systems/AliasSystem.h"
#include "Systems/CombatSystem.h"
#include "Systems/DelaySystem.h"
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

    actor->NotifyAnimationGraph("BleedoutStart");

    state->nextStateGameTime = RE::Calendar::GetSingleton()->GetHoursPassed() + (6.0f / 360.0f);

    actor->EvaluatePackage(true);
  }

  void EnterFlee(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    logger::info("{} entered Flee state.", actor->GetName());

    Systems::State::Set(actor, YieldState::Flee);
    // Systems::Delay::DelayedCower(actor, 10.0f);

    actor->NotifyAnimationGraph("BleedoutStop");

    actor->EvaluatePackage(true);
  }

  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    logger::info("{} entered Cower state.", actor->GetName());

    Systems::State::Set(actor, YieldState::Cower);
    // Systems::Delay::DelayedRecover(actor, 15.0f);

    actor->NotifyAnimationGraph("IdleCowering");

    actor->EvaluatePackage(true);
  }

  void EnterRecover(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    logger::info("{} entered Recovery state.", actor->GetName());

    Systems::State::Set(actor, YieldState::Recover);

    actor->NotifyAnimationGraph("IdleDefaultActorState");

    actor->EvaluatePackage(true);
  }

  void EnterLastStand(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    Systems::Alias::Release(actor);   // CAREFUL!!
    Systems::Combat::StartCombat(actor);

    Systems::State::Set(actor, YieldState::LastStand);
    Systems::State::Unset(actor);

    actor->EvaluatePackage(true);
  }

  void StopYield(RE::Actor* actor) {
    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    Systems::Faction::Remove(actor, Forms::GetYieldFaction());
  }

  void Update(RE::Actor* actor, ActorState& state) {
    if (!actor) return;

    switch(state.actorState) {

      case YieldState::Bleedout: {

        auto currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();

        if (currentTime < state.nextStateGameTime)
          return;

        Systems::Yield::EnterFlee(actor);
        break;
      }
    }
  }
}
