#pragma once

namespace RE {
  class Actor;
}

namespace SG::Systems::Faction {
  void AddYieldFaction(RE::Actor* actor);
  void RemoveYieldFaction(RE::Actor* actor);
  bool HasYieldFaction(RE::Actor* actor);
}
