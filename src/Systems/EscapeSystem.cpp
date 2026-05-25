#include "pch.h"

#include "systems/EscapeSystem.h"

namespace SG::Systems::Escape {
  void Start(RE::Actor* actor) {
    if (!actor) return;

    // Could be redundant
    actor->StopCombat();
    actor->EvaluatePackage();

    // actor->
  }

  void Stop(RE::Actor* actor) {
    if (!actor) return;
  }
}
