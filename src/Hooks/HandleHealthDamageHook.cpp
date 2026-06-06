#include "pch.h"
#include "Hooks/HandleHealthDamageHook.h"
#include "Registry/RuntimeCache.h"

namespace SG::Hooks {
  void __fastcall HandleHealthDamageHook::Thunk(
    RE::Actor* a_this, RE::Actor* a_attacker, float a_damage
  ) {
    g_original(a_this, a_attacker, a_damage);  // Apply damage normally

    // After damage, block the stagger flag if yielded
    if (a_this && Registry::RuntimeCache::HasActorState(a_this)) {
      if (auto* process = a_this->GetActorRuntimeData().currentProcess) {
        process->unk108 &= ~(1ULL << 15);
      }
      a_this->SetGraphVariableBool("bStagger", false);
    }
  }

  void HandleHealthDamageHook::Install() {
    if (MH_Initialize() != MH_OK && MH_Initialize() != MH_ERROR_ALREADY_INITIALIZED) {
      logger::error("MinHook init failed");
      return;
    }

    REL::Relocation<std::uintptr_t> vtbl{ RE::Actor::VTABLE[0] };
    auto* vtablePtr = reinterpret_cast<uintptr_t*>(vtbl.get());
    auto target = reinterpret_cast<void*>(vtablePtr[0x104]);

    if (MH_CreateHook(
      target,
      reinterpret_cast<void*>(&Thunk),
      reinterpret_cast<void**>(&g_original)
    ) == MH_OK) {
      MH_EnableHook(target);
      logger::info("HandleHealthDamage hook installed (vtable 0x104)");
    } else {
      logger::error("Failed to hook HandleHealthDamage");
    }
  }
}
