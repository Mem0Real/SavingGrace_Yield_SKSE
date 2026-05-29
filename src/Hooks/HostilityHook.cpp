#include "pch.h"

#include "Hooks/HostilityHook.h"

// Assuming these are your custom includes
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"

namespace SG::Hooks {

  bool Hostility::IsHostileToActorHook(RE::Actor* a_this, RE::Actor* a_target) {

    // If either actor is invalid, fallback to the original engine function safely
    if (!a_this || !a_target) {
      return _IsHostileToActor(a_this, a_target);
    }

    // Helper lambda to check if an actor is currently in a yielded/non-hostile state
    auto isNonHostile = [](RE::Actor* actor) -> bool {
      auto* state = SG::Registry::RuntimeCache::GetActorState(actor);
      if (state) {
        switch (state->actorState) {
          case SG::YieldState::Bleedout:
          case SG::YieldState::Flee:
          case SG::YieldState::Cower:
          case SG::YieldState::Recover:
            return true;

          default:
          return false;
        }
      }
      return false;
    };

    // SOLVING YOUR ISSUE:
    // If the attacker is yielded OR the target is yielded, they are NOT hostile to each other.
    // This stops guards from attacking the NPC, AND stops the NPC from attacking guards.
    if (isNonHostile(a_this) || isNonHostile(a_target)) {
      logger::info("bypassed");
      return false;
    }

    // If neither is yielded, run the original vanilla game logic
    return _IsHostileToActor(a_this, a_target);
  }

  void Hostility::Install() {
    REL::Relocation<std::uintptr_t> targetFunc{ REL::RelocationID(36537, 37537) };

    // 1. Initialize MinHook (It returns ALREADY_INITIALIZED if another mod did it first, which is fine)
    if (MH_Initialize() != MH_OK && MH_Initialize() != MH_ERROR_ALREADY_INITIALIZED) {
      logger::error("Failed to initialize MinHook!");
      return;
    }

    // 2. Create the Detour
    // - Arg 1: The target function address
    // - Arg 2: Your custom hook function
    // - Arg 3: The address of your raw pointer to store the original function bridge
    if (MH_CreateHook(
      reinterpret_cast<void*>(targetFunc.address()),
      reinterpret_cast<void*>(IsHostileToActorHook),
      reinterpret_cast<void**>(&_IsHostileToActor)
    ) != MH_OK) {
      logger::error("Failed to create MinHook for IsHostileToActor!");
      return;
    }

    // 3. Enable the Detour
    if (MH_EnableHook(reinterpret_cast<void*>(targetFunc.address())) != MH_OK) {
      logger::error("Failed to enable MinHook for IsHostileToActor!");
      return;
    }

    logger::info("Successfully detoured IsHostileToActor at address: {:X}", targetFunc.address());
  }
}
