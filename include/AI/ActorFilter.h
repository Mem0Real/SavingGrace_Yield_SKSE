#pragma once

namespace RE {
  class Actor;
}

namespace SG::AI {
  bool IsValidActor(RE::Actor* actor);
  bool IsHostileNPC(RE::Actor* actor);
  bool IsHostileCreature(RE::Actor* actor);
  bool IsPlayerOrFollower(RE::Actor* actor);
  bool IsGenericNPC(RE::Actor* actor);
  bool HasYieldedMaster(RE::Actor* actor);
}
