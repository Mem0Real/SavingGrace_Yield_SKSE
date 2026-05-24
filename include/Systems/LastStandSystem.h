#pragma once

namespace RE {
  class Actor;
}

namespace SG::Systems {
 namespace LastStand {
   bool IsInLastStand(RE::Actor* actor);
   void Enter(RE::Actor* actor);
   void Exit(RE::Actor* actor);
 }
}
