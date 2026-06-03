#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Systems/CleanupSystem.h"

namespace SG::Systems::Yield {
  void StopYield(RE::Actor* actor) {
    if(!actor) return;
    Systems::Cleanup::Clean(actor);
  }
}
