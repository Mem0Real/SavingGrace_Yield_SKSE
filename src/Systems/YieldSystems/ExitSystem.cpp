#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanUpSystem.h"
#include "Systems/CombatSystem.h"

namespace SG::Systems::Yield {
  void Exit(RE::Actor* actor) {
    if (!actor) return;

    logger::info("Exit System: {}", actor->GetName());

    CleanUp::Actor(actor);  // Remove from stored state
    CleanUp::Flags(actor);
    CleanUp::UIElements(actor);

    actor->SetDelete(true); // Solved it?? That's awesome. Need more testing though

    // actor->KillImpl(nullptr, 0.0f, true, true);
  }
}
