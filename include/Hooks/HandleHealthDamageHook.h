#pragma once

namespace RE {
    class Actor;
}

namespace SG::Hooks {
  class HandleHealthDamageHook {
    public:
      static void Install();

      using Func = void (*)(RE::Actor*, RE::Actor*, float);
      static inline Func g_original = nullptr;

      static void __fastcall Thunk(RE::Actor* a_this, RE::Actor* a_attacker, float a_damage);
  };
}
