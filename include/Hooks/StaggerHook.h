#pragma once

namespace RE {
  class Actor;
}

namespace SG::Hooks {
  class Stagger {
    public:
      static void Install();

    private:
      struct ProcessHitEvent {
        static void thunk(RE::Actor* target, RE::HitData* hitData);

        static inline REL::Relocation<decltype(thunk)> func;
      };
  };
}
