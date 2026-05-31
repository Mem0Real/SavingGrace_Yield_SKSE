#include "pch.h"

#include "AI/ActorFilter.h"
#include "Data/YieldType.h"

namespace SG::AI {
  bool IsValidActor(RE::Actor* actor) {
    if (!actor) return false;
    if (actor->IsDead()) return false;
    if (actor->IsDisabled()) return false;
    if (!actor->GetActorBase()) return false;
    if (!actor->IsHumanoid()) return false;

    return true;
  }
}
