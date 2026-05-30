#include "pch.h"

#include "AI/ActorFilter.h"

namespace SG::AI {
  bool IsValidActor(RE::Actor* actor) {
    if (!actor) return false;
    if (actor->IsDead()) return false;
    if (actor->IsDisabled()) return false;
    if (!actor->GetActorBase()) return false;

    return true;
  }

  bool IsHumanoid(RE::Actor* actor) {
    if (!actor) return false;

    return actor->IsHumanoid();
  }

  bool IsCreature(RE::Actor* actor) {
    if (!actor) return false;

    return !IsHumanoid(actor);
  }

  bool IsGuard(RE::Actor* actor) {
    if (!actor) return false;

    return actor->IsGuard();
  }
}
