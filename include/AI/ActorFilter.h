#pragma once

namespace RE {
  class Actor;
}

namespace SG::AI {
  bool IsValidActor(RE::Actor* actor);
  bool IsHostileCreature(RE::Actor* actor);
  bool IsPlayerOrFollower(RE::Actor*);
  // bool IsPlayer(RE::Actor* actor);
}
