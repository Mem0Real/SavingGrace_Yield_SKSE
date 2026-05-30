#include "pch.h"

#include "Hooks/HostilityHook.h"

#include "AI/ActorFilter.h"
#include "Registry/RuntimeCache.h"
#include "Utils/YieldUtils.h"

namespace SG::Hooks {
  using namespace Utils::YieldUtils;

  bool __fastcall Hostility::Hook_Hostility(RE::Actor* a_this, RE::Actor* a_target, int a_relationship, uint8_t a_flag) {
    if (!a_this || !a_target || AI::IsCreature(a_this) || AI::IsCreature(a_target))
      return g_original(a_this, a_target, a_relationship, a_flag);

    bool thisYielded = IsYielded(a_this);
    bool targetYielded = IsYielded(a_target);

    // Both yielded
    if (thisYielded && targetYielded)
      return false;

    // Only one yielded
    if (thisYielded || targetYielded) {
      RE::Actor* yieldedActor = thisYielded ? a_this : a_target;
      RE::Actor* otherActor = thisYielded ? a_target : a_this;

      if (IsYieldedGuard(yieldedActor)) {
        logger::info("{} is a yielded guard", yieldedActor->GetName());

        if (IsPlayerOrFollower(otherActor))
          return false;

        logger::info("{} handle like a pro", yieldedActor->GetName());
        return g_original(a_this, a_target, a_relationship, a_flag);
      }

      return false;
    }

    return g_original(a_this, a_target, a_relationship, a_flag);
  }

  void Hostility::Install() {
    if (MH_Initialize() != MH_OK &&
      MH_Initialize() != MH_ERROR_ALREADY_INITIALIZED) {
        logger::error("Failed to initialize MinHook");
        return;
      }

    // REL::Relocation<std::uintptr_t> target{
    //   REL::ID(795210)
    // };

    uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandle(nullptr));
    uintptr_t target = base + 0x6796B0;

    if (MH_CreateHook(
      reinterpret_cast<void*>(target),
      reinterpret_cast<void*>(&Hostility::Hook_Hostility),
      reinterpret_cast<void**>(&g_original)) != MH_OK)
    {
      logger::error("Failed to create hostility hook");
      return;
    }

    if (MH_EnableHook(reinterpret_cast<void*>(target)) != MH_OK) {
      logger::error("Failed to enable hostility hook");
      return;
    }

    logger::info("Hostility hook installed at {:X}", target);
  }
}
