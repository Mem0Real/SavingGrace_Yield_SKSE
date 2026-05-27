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

    auto* lastStandFaction = Forms::GetLastStandFaction();
    if (!lastStandFaction) return;

    actorState->actorState = state;
    // actorState->stateStartTime = RE::Calendar::GetSingleton()->GetHoursPassed();

    actor->AddToFaction(faction, static_cast<int8_t>(state));

    // if (!actor->IsInFaction(faction))
    // else {
    //   actor->RemoveFromFaction(faction);
    //   actor->AddToFaction(faction, static_cast<int8_t>(state));
    // }

    // actor->EvaluatePackage(true);

    logger::info("{} changed rank to {}", actor->GetName(), actor->GetFactionRank(faction, false));
  }

  void Unset(RE::Actor* actor, bool dead) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    auto previousState = state->actorState;
    auto* yieldFaction = Forms::GetYieldFaction();
    auto* lastStandFaction = Forms::GetLastStandFaction();

    switch (previousState) {
      case YieldState::LastStand:
        if (dead)
          actor->RemoveFromFaction(lastStandFaction);
        break;

      default:
        actor->RemoveFromFaction(yieldFaction);
        break;
    }

    state->actorState = YieldState::None;

    actor->EvaluatePackage();
  }

  void ResetStates(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return;

    state->nextStateGameTime = 0.0f;
    state->fleeStartTime = 0.0f;
    state->cowerStartTime = 0.0f;

    state->playerInteracted = false;
  }

  void Update(RE::Actor* actor, ActorState& state) {
    if (!actor || state.actorState == YieldState::LastStand)
      return;

    // actor->SetActivationBlocked(Systems::Interaction::IsInteractionBlocked(actor));
    actor->SetActivationBlocked(
      state.actorState == YieldState::Bleedout ||
      state.actorState == YieldState::Cower
    );

    switch(state.actorState) {

      case YieldState::Bleedout: {

        auto currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();
        if (currentTime < state.nextStateGameTime && !actor->IsInCombat())
          return;

        Systems::Yield::EnterFlee(actor);
        break;
      }

      // If distance reached or max time, move to cower
      case YieldState::Flee: {
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player || !actor->IsInCombat()) return;

        auto distance = actor->GetPosition().GetDistance(player->GetPosition());
        auto currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();

        constexpr float minFleeTime = 10.0f / 360.f;
        constexpr float maxFleeTime = 30.0f / 360.f;

        constexpr float safeDistance = 500.0f;

        const bool minTimeout = (currentTime - state.fleeStartTime) >= minFleeTime;
        const bool timeout = (currentTime - state.fleeStartTime) >= maxFleeTime;

        const bool escaped = distance >= safeDistance;

        if ((escaped && minTimeout) || timeout) {
          logger::info("Escaped: {}, TimeOut: {}", escaped, timeout);
          Systems::Yield::EnterCower(actor);
        }

        break;
      }

      case YieldState::Cower: {
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) return;

        auto distance = actor->GetPosition().GetDistance(player->GetPosition());
        auto currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();

        constexpr float abandonTime = 90.0f / 360.0f;

        const bool playerGone = distance >= 4000.0f;
        const bool timeout = (currentTime - state.cowerStartTime) >= abandonTime;

        if ((playerGone || timeout) && !state.playerInteracted)
          Systems::Yield::EnterRecovery(actor);

        break;
      }

      case YieldState::Recover: {
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) return;

        auto distance = actor->GetPosition().GetDistance(player->GetPosition());

        if (distance >= 6000.0f)
          Systems::Yield::StopYield(actor);

        break;
      }
    }
  }
}
