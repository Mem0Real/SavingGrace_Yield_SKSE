#include "pch.h"

#include "Systems/FactionSystem.h"

#include "Forms/FormLocator.h"

namespace SG::Systems::Faction {
  bool HasYieldFaction(RE::Actor* actor) {
    if (!actor) return false;

    auto* faction = Forms::GetYieldFaction();
    if (!faction) return false;

    return actor->IsInFaction(faction);
  }

  void AddYieldFaction(RE::Actor* actor) {
    if (!actor) return;

    auto* faction = Forms::GetYieldFaction();
    if (!faction) {
      logger::info("Yield faction not found");
      return;
    }

    actor->AddToFaction(faction, 0);
    logger::info("Added {} to yield faction: {}", actor->GetName(), HasYieldFaction(actor));
  }

  void RemoveYieldFaction(RE::Actor* actor) {
    if (!actor) return;

    auto* faction = Forms::GetYieldFaction();
    if (!faction) return;

    actor->RemoveFromFaction(faction);
  }

}
