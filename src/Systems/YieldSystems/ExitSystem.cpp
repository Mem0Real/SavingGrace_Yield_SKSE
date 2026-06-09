#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanUpSystem.h"

namespace SG::Systems::Yield {
  void Exit(RE::Actor* actor) {
    if (!actor) return;

    CleanUp::Actor(actor);
    CleanUp::Flags(actor);
    CleanUp::UIElements(actor);

    logger::info("Exit System");
    actor->Disable();
  }
}
