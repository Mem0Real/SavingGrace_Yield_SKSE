#pragma once

namespace RE {
    class Actor;
}

namespace SG::Hooks {
    class StaggerBlock {
    public:
        static void Install();

    private:
        // ApplyDamage: (Actor* victim, Actor* attacker, float damage)
        using ApplyDamageFunc = bool (*)(RE::Actor*, RE::Actor*, float);
        static inline ApplyDamageFunc g_applyDamageOrig = nullptr;

        static bool __fastcall ApplyDamageThunk(RE::Actor* a_this, RE::Actor* a_attacker, float a_damage);
    };
}
