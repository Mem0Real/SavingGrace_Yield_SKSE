#pragma once

namespace RE {
  class Actor;
  class TESPackage;
}

namespace SG::Systems::Package {

  void Apply(
    RE::Actor* actor,
    RE::TESPackage* package
  );
}
