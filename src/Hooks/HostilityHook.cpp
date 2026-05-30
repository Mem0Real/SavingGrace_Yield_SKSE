#include "pch.h"

#include "Hooks/HostilityHook.h"
#include "Util/YieldUtils.h"
#include "Registry/RuntimeCache.h"

namespace SG::Hooks {

 bool __fastcall Hostility::Hook_Hostility(RE::Actor* a_this, RE::Actor* a_target, int unk_int, uint8_t unk_uint8_t) {
    if (!a_this || !a_target) return false;

    logger::info(
        "Hostility check {:08X} -> {:08X}",
        a_this->GetFormID(),
        a_target->GetFormID()
    );

    auto* state1 = Registry::RuntimeCache::GetActorState(a_this);
    auto* state2 = Registry::RuntimeCache::GetActorState(a_target);

    if (!state1 && !state2)
      return g_original(a_this, a_target, unk_int, unk_uint8_t);

    if ((state1 && YieldUtils::IsYieldedState(state1->actorState) ||
      state2 && YieldUtils::IsYieldedState(state2->actorState))) {
      logger::info(
        "Blocked hostility {:08X} -> {:08X}",
        a_this->GetFormID(),
        a_target->GetFormID()
      );

      return false;
    }

    // TEMP TEST
    // return true;

    return g_original(a_this, a_target, unk_int, unk_uint8_t);
  }

  void Hostility::Install() {
    MH_Initialize();

    uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandle(nullptr));

    uintptr_t target = base + 0x6796B0; // placeholder for now

    MH_CreateHook(
      reinterpret_cast<LPVOID>(target),
      reinterpret_cast<LPVOID>(&Hostility::Hook_Hostility),
      reinterpret_cast<LPVOID*>(&g_original)
    );

    MH_EnableHook(reinterpret_cast<LPVOID>(target));

    logger::info("installing hostility hook");
  }
}
