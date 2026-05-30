#include "pch.h"

#include "Hooks/HostilityHook.h"

namespace SG::Hooks {

 bool __fastcall Hostility::Hook_Hostility(void* a1, void* a2) {
    if (!a1 || !a2)
      return false;

    // TEMP TEST
    // return true;

    logger::info("Hostility hook fired!");
    return false;
  }

  void Hostility::Install() {
    MH_Initialize();

    uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandle(nullptr));

    uintptr_t target = base + 0x6B74E0; // placeholder for now

    MH_CreateHook(
      reinterpret_cast<LPVOID>(target),
      reinterpret_cast<LPVOID>(&Hostility::Hook_Hostility),
      reinterpret_cast<LPVOID*>(&g_original)
    );

    MH_EnableHook(reinterpret_cast<LPVOID>(target));

    logger::info("installing hostility hook");
  }
}
