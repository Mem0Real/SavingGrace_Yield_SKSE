#pragma once

namespace RE {
  class Actor;
}

namespace SG::AI {
  bool IsValidActor(RE::Actor* actor);
  bool IsHostileNPC(RE::Actor* actor);
  bool IsHostileCreature(RE::Actor* actor);
  bool IsPlayerOrFollower(RE::Actor* actor);
  // bool IsPlayer(RE::Actor* actor);
  bool IsDisposableHostile(RE::Actor* actor);
}
