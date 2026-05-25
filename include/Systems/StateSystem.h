#pragma once

namespace RE {
  class Actor;
  class TESFaction;
}

namespace SG {
  enum class YieldState : uint8_t;
}

namespace SG::Systems::State {
  void Set(RE::Actor* actor, YieldState state);
  void Unset(RE::Actor* actor);
}
