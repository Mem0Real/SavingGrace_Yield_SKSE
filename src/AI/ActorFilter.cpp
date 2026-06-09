#include "pch.h"

#include "AI/ActorFilter.h"
#include "Config/Settings.h"
#include "Data/YieldType.h"
#include "Utils/YieldUtils.h"

namespace SG::AI {
  bool IsValidActor(RE::Actor* actor) {
    if (!actor) return false;

    auto& cfg = SG::Config::Settings::Get();

    if (actor->IsDead()) return false;
    if (actor->IsDisabled()) return false;
    if (cfg.excludeEssential && actor->IsEssential()) return false;
    if (cfg.excludeProtected && actor->IsProtected()) return false;
    if (cfg.excludeSummoned && actor->IsSummoned()) return false;
    if (cfg.excludeChildren && actor->IsChild()) return false;

    if (!actor->GetActorBase()) return false;
    if (cfg.excludeAnimals && !actor->IsHumanoid()) return false;

    return true;
  }


  bool IsHostileNPC(RE::Actor* actor) {
    if (!actor) return false;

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

  bool IsGenericNPC(RE::Actor* actor) {
    if (!actor) return false;
    if (actor->IsEssential()) return false;
    if (actor->GetActorBase()->IsUnique()) return false;
    if (actor->IsGuard()) return false;

    return true;
  }

  bool IsHostileCreature(RE::Actor* actor) {
    if (!actor) return false;
    if (!actor->IsAnimal()) return false;

    auto combatGroup = actor->GetCombatGroup();

    return combatGroup != 0;
  }

  bool HasYieldedMaster(RE::Actor* actor) {
    if (!actor) return false;

    logger::info("{} summoned: {}, reanimated: {}", actor->GetName(), actor->IsSummoned(), actor->IsReanimated());
    return actor->IsSummoned() || actor->IsReanimated();
  }
}
