#include "pch.h"

#include "Systems/LastStandSystem.h"

#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"

namespace SG::Systems::LastStand {
  bool IsInLastStand(RE::Actor* actor) {
    if (!actor) return false;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return false;

    return state->lastStand;
  }

  void Enter(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->yielding = false;
    state->lastStand = true;
    state->actorState = YieldState::LastStand;

    Systems::Combat::Release(actor);

    // actor->DrawWeaponMagicHands(true);
    // actor->RequestDetectionLevel(RE::PlayerCharacter::GetSingleton(), RE::DETECTION_PRIORITY::kHigh);
  }

  void Exit(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->lastStand = false;
    state->actorState = YieldState::None;
  }
}
