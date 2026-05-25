#pragma once

namespace RE {
  class Actor;
}

namespace SG::Systems::Distance {
  bool IsFarEnough(RE::Actor* actor, float distance);
}
