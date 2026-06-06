#include "pch.h"
#include "Hooks/StaggerBlockHook.h"
#include "Registry/RuntimeCache.h"

namespace SG::Hooks {
    bool __fastcall StaggerBlock::ApplyDamageThunk(
        RE::Actor* a_this, RE::Actor* a_attacker, float a_damage
    ) {
        bool wasYielded = a_this && Registry::RuntimeCache::HasActorState(a_this);

        // Apply damage normally
        bool result = g_applyDamageOrig(a_this, a_attacker, a_damage);

        // If yielded, immediately suppress any stagger the function triggered
        if (wasYielded) {
            a_this->actorState2.staggered = 0;
            a_this->SetGraphVariableBool("bStagger", false);
            a_this->SetGraphVariableInt("staggerDirection", 0);
            a_this->SetGraphVariableFloat("staggerMagnitude", 0.f);
        }

        return result;
    }

    void StaggerBlock::Install() {
        if (MH_Initialize() != MH_OK && MH_Initialize() != MH_ERROR_ALREADY_INITIALIZED) {
            logger::error("MinHook init failed for StaggerBlock");
            return;
        }

        // ApplyDamage: base + RVA 0x6BC4A0
        uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandle(nullptr));
        uintptr_t applyDamageAddr = base + 0x6BC4A0;

        logger::info("ApplyDamage target: {:X}", applyDamageAddr);

        if (MH_CreateHook(
            reinterpret_cast<void*>(applyDamageAddr),
            reinterpret_cast<void*>(&ApplyDamageThunk),
            reinterpret_cast<void**>(&g_applyDamageOrig)
        ) == MH_OK) {
            MH_EnableHook(reinterpret_cast<void*>(applyDamageAddr));
            logger::info("StaggerBlock hook installed (ApplyDamage)");
        } else {
            logger::error("Failed to hook ApplyDamage");
        }
    }
}
