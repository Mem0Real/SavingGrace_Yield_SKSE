#include "pch.h"

#include "Systems/EscapeSystem.h"

#include "Registry/RuntimeCache.h"

namespace SG::Systems::Escape {
  bool IsEscaping(RE::Actor* actor) {
    if (!actor) return false;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return false;

    return state->escaping;
  }

  void StartEscape(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->escaping = true;
    state->actorState = YieldState::Escaping;

    actor->EvaluatePackage();
    actor->NotifyAnimationGraph("bleedoutStop");
  }
}
