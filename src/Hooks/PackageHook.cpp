#include "pch.h"

#include "Hooks/PackageHook.h"
#include "Data/SharedState.h"

namespace SG::Hooks {

  __int64 __fastcall Package::Hook_Package(
    __int64 a1,
    __int64 a2,
    __int64 a3,
    RE::Actor* a_actor)
  {
    if (a_actor == SG::Shared::g_targetActor &&
        SG::Shared::g_createdPackage)
    {
      logger::info("PACKAGE HOOK HIT");

      a2 = reinterpret_cast<__int64>(SG::Shared::g_createdPackage);
    }

    return g_original(a1, a2, a3, a_actor);
  }

  void Package::Install() {

    if (MH_Initialize() != MH_OK &&
        MH_Initialize() != MH_ERROR_ALREADY_INITIALIZED) {
      logger::error("MinHook init failed");
      return;
    }

    uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandle(nullptr));

    uintptr_t target = base + 0x6CD930; // replace later with real RVA

    if (MH_CreateHook(
      reinterpret_cast<void*>(target),
      reinterpret_cast<void*>(&Package::Hook_Package),
      reinterpret_cast<void**>(&g_original)) != MH_OK)
    {
      logger::error("Failed to create hook");
      return;
    }

    MH_EnableHook(reinterpret_cast<void*>(target));

    logger::info("Package hook installed at {:X}", target);
  }

}
