#include "pch.h"

#include "Systems/FactionSystem.h"

#include "Forms/FormLocator.h"

namespace SG::Systems::Faction {
  void Add(RE::Actor* actor, RE::TESFaction* faction, int8_t rank) {
    if (!actor || !faction) return;

    actor->AddToFaction(faction, rank);
  }

  void Remove(RE::Actor* actor, RE::TESFaction* faction) {
    if (!actor || !faction) return;
    actor->RemoveFromFaction(faction);
  }

  bool Has(RE::Actor* actor, RE::TESFaction* faction) {
    if (!actor || !faction) return false;
    return actor->IsInFaction(faction);
  }
}
