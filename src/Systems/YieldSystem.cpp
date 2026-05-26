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

  /*
    So there are three methods I can implement the transition system for each states
    1) Through the ScheduleSystem just by setting the stateStartTime in StateSystem and
        nextStartTime to decide the delay from bleedout -> flee.
        Flee->cower transition is decided by distance factor but we can add another timer layer
        to put a cap.

        => This depends on faction change and leaves package management to quest alias itself

    2) Through DelaySystem I can time the correct sequence. Afterwards, I can use PackageSystem's
        PutCreatedPackage so I can place the packages I want. It wont be problematic because
        the quest alias will prioritize custom packages.

        => This gives us direct acess to which packages we wish to add and not depend on factions
            to handle package changes.

    3) Mix & Match(Best Route): Keep the faction & aliase and use the DelaySystem
        => This will give us a reliable package change because we're using skyrim's default AI package
            resolution. I'm still not loving the delay system though because time goes even if I'm in
            menu which is unimmersive af...
   */

  void EnterBleedout(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    // state->nextStartTime = RE::Calendar::GetSingleton()->GetHoursPassed() + 0.003f;

    logger::info("{} entered Bleedout state.", actor->GetName());

    Systems::Alias::Assign(actor);

    Systems::Combat::StopCombat(actor);
    Systems::State::Set(actor, YieldState::Bleedout);
    Systems::Delay::DelayedFlee(actor, 6.0f);

    actor->NotifyAnimationGraph("BleedoutStart");

    // Systems::Package::Apply(actor, Forms::GetBleedoutPackage());

    actor->EvaluatePackage(true);
  }

  void EnterFlee(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    logger::info("{} entered Flee state.", actor->GetName());

    Systems::State::Set(actor, YieldState::Flee);
    Systems::Delay::DelayedCower(actor, 10.0f);

    actor->NotifyAnimationGraph("BleedoutStop");

    // Systems::Package::Apply(actor, Forms::GetFleePackage());

    actor->EvaluatePackage(true);
  }

  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    logger::info("{} entered Cower state.", actor->GetName());

    Systems::State::Set(actor, YieldState::Cower);
    Systems::Delay::DelayedRecover(actor, 15.0f);

    actor->NotifyAnimationGraph("IdleCowering");

    // Systems::Package::Apply(actor, Forms::GetCowerPackage());

    actor->EvaluatePackage(true);
  }

  void EnterRecover(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    logger::info("{} entered Recovery state.", actor->GetName());

    Systems::State::Set(actor, YieldState::Recover);

    actor->NotifyAnimationGraph("IdleDefaultActorState");

    // Systems::State::Set(actor, YieldState::Recover);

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
}
