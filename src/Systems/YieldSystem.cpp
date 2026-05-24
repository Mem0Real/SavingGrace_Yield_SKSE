#include "pch.h"

#include "AI/ActorFilter.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/EscapeSystem.h"
#include "Systems/YieldSystem.h"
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

    Systems::Combat::Suppress(actor, 5.0f);
    Systems::Escape::StartEscape(actor);
    Systems::Combat::StopCombat(actor);

    actor->EvaluatePackage();
    actor->DrawWeaponMagicHands(false);
  }

  void StopYield(RE::Actor* actor) {
    auto* state = Registry::RuntimeCache::GetActorState(actor);

    if (!state) return;

    state->yielding = false;
    state->escaping = false;
    state->actorState = YieldState::None;

    Systems::Combat::Release(actor);
  }

  void Update(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if(!state) return;

    if (state->yielding && !Systems::Combat::IsSuppressed(actor))
      StopYield(actor);
  }
}
