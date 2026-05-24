#pragma once

namespace RE {
    class Actor;
}

namespace SG::Systems::Yield {
    bool IsYielding(RE::Actor* actor);
    bool CanYield(RE::Actor* actor);
    void StartYield(RE::Actor* actor);
    void StopYield(RE::Actor* actor);
    void Reset(RE::Actor* actor);

    void Update(RE::Actor* actor);
}
