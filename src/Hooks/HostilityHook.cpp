#include "pch.h"

#include "Hooks/HostilityHook.h"

#include "AI/ActorFilter.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Utils/YieldUtils.h"

namespace SG::Hooks {
  using namespace Utils::YieldUtils;

  bool __fastcall Hostility::Hook_Hostility(
    RE::Actor* a_this,
    RE::Actor* a_target,
    int a_relationship,
    uint8_t a_flag
  ) {
    if (!a_this || !a_target)
      return g_original(a_this, a_target, a_relationship, a_flag);

    auto* thisState = Registry::RuntimeCache::FindActorState(a_this);
    auto* targetState = Registry::RuntimeCache::FindActorState(a_target);

    bool thisYielded = thisState && IsYieldedState(thisState->yieldState);
    bool targetYielded = targetState && IsYieldedState(targetState->yieldState);

    // Both yielded
    if (thisYielded && targetYielded)
      return false;

    // If one yielded
    if (thisYielded || targetYielded) {
      RE::Actor* otherActor = thisYielded ? a_target : a_this;

      // Fight hostile animals
      if (AI::IsHostileCreature(otherActor))
        return g_original(a_this, a_target, a_relationship, a_flag);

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

    // HOW ITS GOING TO BE
    // REL::Relocation<std::uintptr_t> target{ RELOCATION_ID(38819, 39849) };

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
  }
}
