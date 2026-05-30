#include "pch.h"

#include "Systems/StateSystem.h"

#include "Data/YieldType.h"
#include "Forms/FormLocator.h"
#include "Registry/RuntimeCache.h"
#include "Systems/YieldSystem.h"
#include "Systems/InteractionSystem.h"

namespace SG::Systems::State {
  void Set(RE::Actor* actor, YieldState state) {
    if (!actor) return;

    auto* actorState = Registry::RuntimeCache::GetActorState(actor);
    if (!actorState) return;

    auto* faction = Forms::GetYieldFaction();
    if (!faction) return;

    // auto* lastStandFaction = Forms::GetLastStandFaction();
    // if (!lastStandFaction) return;

    actorState->actorState = state;
    // actorState->stateStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();

    actor->AddToFaction(faction, static_cast<int8_t>(state));

    // if (!actor->IsInFaction(faction))
    // else {
    //   actor->RemoveFromFaction(faction);
    //   actor->AddToFaction(faction, static_cast<int8_t>(state));
    // }

    // actor->EvaluatePackage(true);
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

    // auto* state = Registry::RuntimeCache::GetActorState(actor);
    // if (!state) return;

    // state->actorState = YieldState::None;

    // actor->EvaluatePackage();
  }

  // void ResetStates(RE::Actor* actor) {
  //   if (!actor) return;

  //   auto* state = Registry::RuntimeCache::GetActorState(actor);
  //   if (!state) return;

  //   state->nextStateGameTime = 0.0f;
  //   state->fleeStartTime = 0.0f;
  //   state->cowerStartTime = 0.0f;

  //   state->playerInteracted = false;
  // }
}
