#pragma once

namespace RE {
  class Actor;
}

namespace SG::AI {
  bool IsValidActor(RE::Actor* actor);
  bool IsHumanoid(RE::Actor* actor);
  bool IsCreature(RE::Actor* actor);
  bool IsGuard(RE::Actor* actor);
}
