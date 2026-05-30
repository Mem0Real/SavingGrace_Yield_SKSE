#pragma once

namespace SG::Hooks {

  class Hostility {
    public:
      using HostilityFunc = bool(__fastcall*)(void*, void*);

      static inline HostilityFunc g_original = nullptr;

      static bool __fastcall Hook_Hostility(void* a1, void* a2);

      static void Install();
  };
}
