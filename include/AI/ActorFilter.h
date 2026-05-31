#pragma once

namespace RE {
  class Actor;
}

namespace SG::AI {
  bool IsValidActor(RE::Actor*);
  bool IsHostileCreature(RE::Actor*);
  bool IsPlayerOrFollower(RE::Actor*);
}
