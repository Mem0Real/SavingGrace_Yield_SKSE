#pragma once

namespace RE {
    class Actor;
}

namespace SG::Systems::Combat {
  bool IsSuppressed(RE::Actor* actor);
  void Suppress(RE::Actor* actor, float duration);
  void Release(RE::Actor* actor);

  void StopCombat(RE::Actor* actor);
}
