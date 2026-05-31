#pragma once

namespace RE {
  class Actor;
}

namespace SG::AI {
  bool IsValidActor(RE::Actor* actor);
  bool HasYielded(RE::Actor* actor);
}
