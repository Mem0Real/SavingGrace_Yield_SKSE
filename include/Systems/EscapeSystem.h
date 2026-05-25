#pragma once

namespace RE {
  class Actor;
}

namespace SG::Systems::Escape {
  void Start(RE::Actor* actor);
  void Stop(RE::Actor* actor);
}
