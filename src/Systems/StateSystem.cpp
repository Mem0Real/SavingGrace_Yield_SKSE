#include "pch.h"

#include "Systems/StateSystem.h"

#include "Forms/FormLocator.h"
#include "Registry/RuntimeCache.h"

namespace SG::Systems::State {
  void Set(RE::Actor* actor, YieldState state) {
    if (!actor) return;

    auto* actorState = Registry::RuntimeCache::GetActorState(actor);
    if (!actorState) return;

    auto* faction = Forms::GetYieldFaction();
    if (!faction) {
      logger::critical("Y Faction not found");
      return;
    }

    auto* lastStandFaction = Forms::GetLastStandFaction();

    if (!lastStandFaction) {
      logger::critical("LS Faction not found");
      return;
    }

    actorState->actorState = state;
    actorState->stateStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();

    // if (!actor->IsInFaction(faction))
      actor->AddToFaction(faction, static_cast<int8_t>(state));
    // else {
    //   actor->RemoveFromFaction(faction);
    //   actor->AddToFaction(faction, static_cast<int8_t>(state));
    // }

    logger::info("Added {} to Yield Faction with rank {}", actor->GetName(), actor->GetFactionRank(faction, false));
    // actor->EvaluatePackage();
  }

  void Unset(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);

    if (!state) return;

    auto previousState = state->actorState;

    auto* yieldFaction = Forms::GetYieldFaction();

    auto* lastStandFaction = Forms::GetLastStandFaction();

    switch (previousState) {
      case YieldState::LastStand:
      actor->RemoveFromFaction(lastStandFaction);
      break;

      default:
      actor->RemoveFromFaction(yieldFaction);
      break;
    }

    state->actorState = YieldState::None;

    actor->EvaluatePackage();
  }
}
