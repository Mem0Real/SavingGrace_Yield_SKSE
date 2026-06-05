#pragma once

namespace RE {
  class Actor;
}

namespace SG {
  struct ActorState;
}

namespace SG::Systems::Transition {
  void Update(RE::Actor* actor, ActorState& state);
}
