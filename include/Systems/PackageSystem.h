#pragma once

namespace RE {
  class Actor;
  class TESPackage;
}

namespace SG::Systems::Package {
  void Start(RE::Actor* actor, RE::TESPackage* package);
  void Stop(RE::Actor* actor);
}
