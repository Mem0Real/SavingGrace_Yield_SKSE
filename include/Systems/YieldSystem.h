#pragma once

namespace RE {
    class Actor;
}

namespace SG::Systems::Yield {
    void EnterBleedout(RE::Actor* actor);
    void GetUp(RE::Actor* actor);
    void EnterFlee(RE::Actor* actor);
    void EnterCower(RE::Actor* actor);
    void EnterRecover(RE::Actor* actor);
    void EnterLastStand(RE::Actor* actor);
    void Exit(RE::Actor* actor);
}
