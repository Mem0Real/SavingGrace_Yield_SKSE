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
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->originalAggression = actor->AsActorValueOwner()->GetActorValue(RE::ActorValue::kAggression);

    state->suppressUntil = Util::GameTime::GetRuntime() + duration;

    actor->AsActorValueOwner()->SetActorValue(
      RE::ActorValue::kAggression,
      0.0f
    );

    StopCombat(actor);
  }

  void Release(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->suppressUntil = 0.0f;

    actor->AsActorValueOwner()->SetActorValue(
      RE::ActorValue::kAggression,
      state->originalAggression
    );

    actor->EvaluatePackage();
  }

  void StopCombat(RE::Actor* actor) {
    if (!actor) return;

    actor->StopCombat();
    actor->StopAlarmOnActor();
    actor->DrawWeaponMagicHands(false);
    actor->StopInteractingQuick(true);
    actor->DrawWeaponMagicHands(false);
    actor->EndInterruptPackage(true);
    actor->NotifyAnimationGraph("IdleForceDefaultState");

    actor->EvaluatePackage();

    auto* player = RE::PlayerCharacter::GetSingleton();

    player->StopCombat();
    player->StopAlarmOnActor();

    actor->EvaluatePackage(true);
  }
}
