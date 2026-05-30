#pragma once

namespace RE {
  class Actor;
}

namespace SG::Hooks {

  class Hostility {
    public:
      using HostilityFunc = bool(__fastcall*)(RE::Actor*, RE::Actor*, int, uint8_t);

      static inline HostilityFunc g_original = nullptr;

      static bool __fastcall Hook_Hostility(RE::Actor*, RE::Actor*, int, uint8_t);

      static void Install();
  };
}
