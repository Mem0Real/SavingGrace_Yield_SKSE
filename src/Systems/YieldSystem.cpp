#include "pch.h"

#include <RE/S/SkyrimVM.h>
#include <RE/I/IStackCallbackFunctor.h>

#include "Systems/YieldAltSystem.h"

#include "AI/ActorFilter.h"
#include "Forms/FormLocator.h"
#include "Registry/RuntimeCache.h"
#include "Systems/AliasSystem.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanupSystem.h"
#include "Systems/DelaySystem.h"
#include "Systems/PackageSystem.h"
#include "Systems/FactionSystem.h"

namespace SG::Systems::Yield {

  void EnterBleedout(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetOrCreateActorState(actor);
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

    Systems::Alias::Assign(actor); // Assign NPC to a quest alias slot
    Systems::Combat::StopCombat(actor);
    Systems::Faction::Set(actor, YieldState::Bleedout); // Add a custom package with rank for package management

    // Start the timer to change packages once the bleedout completes
    // Timer is then tracked in the Update function of the EscapeSystem file
    state->nextStateGameTime =
      RE::Calendar::GetSingleton()->GetHoursPassed() + (6.0f / 360.0f);

    Delay::DelayedCall(
      actor,
      0.5f / 360.0f,
      [actor](RE::Actor* target) {

        // TODO make sure we can't make this one better
        // feels expensive no?
        Combat::FlushNearbyCombat(target); // Flush nearby hostiles to stop combat

        // Reverse Ghost State
        auto skyrimVM = RE::SkyrimVM::GetSingleton();
        auto vm = skyrimVM ? skyrimVM->impl : nullptr;
        if (vm) {
          auto typeID = static_cast<RE::VMTypeID>(target->GetFormType());
          auto handle = skyrimVM->handlePolicy.GetHandleForObject(typeID, target);

          RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> cb;
          auto args = RE::MakeFunctionArguments(false);
          vm->DispatchMethodCall(handle, "ObjectReference", "SetGhost", args, cb);
        }
      }
    );

    actor->EvaluatePackage(true);
  }

  void EnterFlee(RE::Actor* actor) {
    if (!actor) return;

    actor->NotifyAnimationGraph("BleedoutStop");

    // Change rank so that we can switch to the "Flee" package
    Systems::Faction::Set(actor, YieldState::Flee);

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    // Initiialize flee timer like before
    state->fleeStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();

    actor->EvaluatePackage(true);
  }

  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    Systems::Faction::Set(actor, YieldState::Cower);

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->cowerStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();
    // state->playerInteracted = false;

    actor->EvaluatePackage(true);
  }

  void EnterRecovery(RE::Actor* actor) {
    if (!actor) return;

    // actor->NotifyAnimationGraph("IdleDefaultActorState");

    Systems::Faction::Set(actor, YieldState::Recover);

    actor->EvaluatePackage(true);
  }

  void EnterLastStand(RE::Actor* actor) {
    if (!actor) return;


    Systems::Alias::Release(actor);   // CAREFUL!!
    Systems::Combat::StartCombat(actor);

    Systems::Faction::Unset(actor); // Remove default "Yield" faction
    Systems::Faction::Set(actor, YieldState::LastStand);  // Add aggressive "LastStand" faction

    actor->EvaluatePackage(true);
  }

  void StopYield(RE::Actor* actor) {
    if (!actor) return;

    if (AI::IsDisposableActor(actor))
      Systems::Cleanup::Actor(actor);

    Systems::Cleanup::Clean(actor);
  }
}
