#pragma once

namespace RE {
  class Actor;
  class TESFaction;
}

namespace SG::Systems::Faction {
  void Add(RE::Actor* actor, RE::TESFaction* faction, int8_t rank = 0);
  void Remove(RE::Actor* actor, RE::TESFaction* faction);
  bool Has(RE::Actor* actor, RE::TESFaction* faction);
}
