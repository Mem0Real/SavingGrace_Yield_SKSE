#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/SharedData.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanUpSystem.h"

namespace SG::Systems::Yield {
  void Exit(RE::Actor* actor) {
    if (!actor) return;

    CleanUp::Actor(actor);
    CleanUp::Flags(actor);
    CleanUp::UIElements(actor);

    // Here's where I should append the npc to the removable point[TODO]

    // For generic npcs
    actor->Disable();
  }
}
