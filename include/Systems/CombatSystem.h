#pragma once

namespace RE {
    class Actor;
}

namespace SG::Systems::Combat {
  void StartCombat(RE::Actor* actor);
  void StopCombat(RE::Actor* actor);
  void FlushNearbyCombat(RE::Actor* target);
  void PacifyOwnedMinions(RE::Actor* actor);
}
