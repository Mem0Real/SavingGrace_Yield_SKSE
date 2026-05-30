#include "pch.h"

#include <RE/S/SkyrimVM.h>
#include <RE/I/IStackCallbackFunctor.h>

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

    actor->NotifyAnimationGraph("BleedoutStart");

    // Flash ghost state to yielding actor so that nearby
    // npcs stop attacking him/her
    auto skyrimVM = RE::SkyrimVM::GetSingleton();
    auto vm = skyrimVM ? skyrimVM->impl : nullptr;
    if (vm) {
      // Cast the FormType to VMTypeID so the handle policy recognizes it
      auto typeID = static_cast<RE::VMTypeID>(actor->GetFormType());
      auto handle = skyrimVM->handlePolicy.GetHandleForObject(typeID, actor);

      RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> cb;
      auto args = RE::MakeFunctionArguments(true);
      vm->DispatchMethodCall(handle, "ObjectReference", "SetGhost", args, cb);
    }

    Systems::Alias::Assign(actor);
    Systems::Combat::StopCombat(actor);
    Systems::State::Set(actor, YieldState::Bleedout);

    state->nextStateGameTime = RE::Calendar::GetSingleton()->GetHoursPassed() + (6.0f / 360.0f);

    Delay::DelayedCall(actor, 0.5f / 3600.0f, [actor](RE::Actor* target) {

      // TODO make sure we can't make this one better
      // feels expensive no?
      Combat::FlushNearbyCombat(target); // Flush nearby hostiles jic?

      auto skyrimVM = RE::SkyrimVM::GetSingleton();
      auto vm = skyrimVM ? skyrimVM->impl : nullptr;
      if (vm) {
        auto typeID = static_cast<RE::VMTypeID>(target->GetFormType());
        auto handle = skyrimVM->handlePolicy.GetHandleForObject(typeID, target);

        RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> cb;
        auto args = RE::MakeFunctionArguments(false);
        vm->DispatchMethodCall(handle, "ObjectReference", "SetGhost", args, cb);
      }
    });

    logger::info("Is {} in combat: {}", actor->GetName(), actor->IsInCombat());
    actor->EvaluatePackage(true);
  }

  void EnterFlee(RE::Actor* actor) {
    if (!actor) return;

    actor->NotifyAnimationGraph("BleedoutStop");

    Systems::State::Set(actor, YieldState::Flee);

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->fleeStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();

    logger::info("Is {} in combat: {}", actor->GetName(), actor->IsInCombat());
    actor->EvaluatePackage(true);
  }

  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    Systems::State::Set(actor, YieldState::Cower);

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->cowerStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();
    // state->playerInteracted = false;

    logger::info("Is {} in combat: {}", actor->GetName(), actor->IsInCombat());
    actor->EvaluatePackage(true);
  }

  void EnterRecovery(RE::Actor* actor) {
    if (!actor) return;

    // actor->NotifyAnimationGraph("IdleDefaultActorState");

    Systems::State::Set(actor, YieldState::Recover);

    logger::info("Is {} in combat: {}", actor->GetName(), actor->IsInCombat());
    actor->EvaluatePackage(true);
  }

  void EnterLastStand(RE::Actor* actor) {
    if (!actor) return;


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

    Systems::State::Unset(actor);
  }
}
