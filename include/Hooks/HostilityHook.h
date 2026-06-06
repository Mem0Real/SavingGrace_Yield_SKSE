#pragma once

namespace RE {
  class Actor;
}

namespace SG::Hooks {
  class Hostility {
    public:
      using HostilityFunc = bool(__fastcall*)(
        RE::Actor*,
        RE::Actor*,
        int,
        uint8_t
      );

      static inline HostilityFunc g_original = nullptr;

      static bool __fastcall Hook_Hostility(
        RE::Actor* a_this,
        RE::Actor* a_target,
        int a_relationship,
        uint8_t a_flag
      );

      static void Install();
  };
}
