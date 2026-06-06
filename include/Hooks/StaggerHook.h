#pragma once

namespace RE {
  class Actor;
}

namespace SG::Hooks {
  class Stagger {
    public:

      static void Thunk(
        RE::Actor* target,
        RE::HitData* hitData
      );

      static inline REL::Relocation<decltype(Thunk)> func;

      static void Install();
  };
}
