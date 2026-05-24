#include "pch.h"

#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Util/GameTime.h"

namespace SG::Systems::Combat {
  bool IsSuppressed(RE::Actor* actor) {
    auto* state =
      Registry::RuntimeCache::GetActorState(actor);

    if (!state) {
      return false;
    }

    return Util::GameTime::GetRuntime() < state->suppressUntil;
  }

  void Suppress(RE::Actor* actor, float duration) {
    if (!actor)  return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state)  return;

    state->suppressUntil = Util::GameTime::GetRuntime() + duration;

    StopCombat(actor);
  }

  void Release(RE::Actor* actor) {
    if (!actor)  return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state)  return;

    state->suppressUntil = 0.0f;

    actor->EvaluatePackage();
  }

  void StopCombat(RE::Actor* actor) {
    if (!actor)  return;

    actor->StopCombat();
    actor->StopAlarmOnActor();
    actor->EvaluatePackage();
    actor->DrawWeaponMagicHands(false);
    actor->NotifyAnimationGraph("IdleForceDefaultState");
  }
}
