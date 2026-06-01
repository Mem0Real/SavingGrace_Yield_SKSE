#include "pch.h"

#include "AI/ActorFilter.h"
#include "Data/YieldType.h"

namespace SG::AI {
  bool IsValidActor(RE::Actor* actor) {
    if (!actor) return false;

    if (actor->IsDead()) return false;
    if (actor->IsDisabled()) return false;
    if (actor->IsEssential()) return false;
    if (actor->IsProtected()) return false;
    if (actor->IsSummoned()) return false;
    if (actor->IsChild()) return false;

    if (!actor->GetActorBase()) return false;
    if (!actor->IsHumanoid()) return false;

    return true;
  }

  bool IsHostileNPC(RE::Actor* actor) {
    if (!actor) return false;

    auto combatGroup = actor->GetCombatGroup();
    return combatGroup != 0;
  }

  bool IsHostileCreature(RE::Actor* actor) {
    if (!actor) return false;
    if (!actor->IsAnimal()) return false;

    auto combatGroup = actor->GetCombatGroup();

    return combatGroup != 0;
  }

  bool IsPlayer(RE::Actor* actor) {
    if (!actor) false;

    return actor && actor == RE::PlayerCharacter::GetSingleton();
  }

  bool IsPlayerOrFollower(RE::Actor* actor) {
    if (!actor) return false;

    if (actor == RE::PlayerCharacter::GetSingleton())
      return true;

    return actor->IsPlayerTeammate();
  }

  bool IsDisposableActor(RE::Actor* actor) {
    if (!actor) return false;
    if (actor->IsEssential()) return false;
    if (actor->GetActorBase()->IsUnique()) return false;

    // Make sure he's not in combat atm
    return !IsHostileNPC(actor);
  }
}
