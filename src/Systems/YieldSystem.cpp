#include "pch.h"

#include "Systems/YieldSystem.h"

#include "AI/ActorFilter.h"
#include "Forms/FormLocator.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/FactionSystem.h"
#include "Systems/PackageSystem.h"
#include "Util/GameTime.h"

namespace SG::Systems::Yield {
  bool IsYielding(RE::Actor* actor) {
    auto* state = Registry::RuntimeCache::GetActorState(actor);

    if (!state) return false;

    return state->yielding;
  }

  bool CanYield(RE::Actor* actor) {
    if (!AI::IsValidActor(actor))
      return false;

    if (!AI::IsHumanoid(actor))
      return false;

    auto* state = Registry::RuntimeCache::GetActorState(actor);

    if (!state || state->yielding || state->lastStand)
      return false;

    return true;
  }

  void Reset(RE::Actor* actor) {
    if (!actor) return;

    Registry::RuntimeCache::RemoveActorState(actor);
  }

  void StartYield(RE::Actor* actor) {
    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->yielding = true;
    state->actorState = YieldState::Yielding;

    Systems::Faction::Add(actor, Forms::GetYieldFaction());
    Systems::Package::Start(actor, Forms::GetFleePackage());
    Systems::Combat::StopCombat(actor);
  }

  void StopYield(RE::Actor* actor) {
    auto* state = Registry::RuntimeCache::GetActorState(actor);

    if (!state) return;

    state->yielding = false;
    state->escaping = false;
    state->actorState = YieldState::None;

    Systems::Faction::Remove(actor, Forms::GetYieldFaction());
  }

  void Update(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if(!state) return;
  }
}
