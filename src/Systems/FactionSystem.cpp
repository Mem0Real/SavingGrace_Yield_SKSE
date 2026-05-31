#include "pch.h"

#include "Systems/FactionSystem.h"

#include "Data/YieldType.h"
#include "Forms/FormLocator.h"
#include "Registry/RuntimeCache.h"
#include "Systems/YieldSystem.h"
#include "Systems/InteractionSystem.h"

namespace SG::Systems::Faction {
  void Set(RE::Actor* actor, YieldState state) {
    if (!actor) return;

    auto* actorState = Registry::RuntimeCache::FindActorState(actor);
    if (!actorState) return;

    auto* faction = Forms::GetYieldFaction();
    if (!faction) return;

    actorState->actorState = state;

    actor->AddToFaction(faction, static_cast<int8_t>(state));
  }

  void Unset(RE::Actor* actor, bool dead) {
    if (!actor) return;

    auto* yieldFaction = Forms::GetYieldFaction();

    if(yieldFaction && actor->IsInFaction(yieldFaction))
      actor->RemoveFromFaction(yieldFaction);

    if (dead) {
      auto* lastStandFaction = Forms::GetLastStandFaction();

      if (lastStandFaction && actor->IsInFaction(lastStandFaction))
        actor->RemoveFromFaction(lastStandFaction);
    }
  }
}
