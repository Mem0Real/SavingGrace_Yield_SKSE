#include "pch.h"

#include "Systems/EscapeSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/InteractionSystem.h"
#include "Systems/YieldSystem.h"

namespace SG::Systems::Escape {
  void Update(RE::Actor* actor, ActorState& state) {
    if (!actor)
      return;

    // actor->SetActivationBlocked(Systems::Interaction::IsInteractionBlocked(actor));

    // actor->SetActivationBlocked(state.actorState == YieldState::Bleedout || state.actorState == YieldState::Cower);

    // Block activation system if bleedingout, fleeing, cowering

    actor->SetActivationBlocked(state.actorState != YieldState::None && state.actorState != YieldState::Recover);

    switch(state.actorState) {
      case YieldState::None:
        break;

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
        if (!player) return;

        auto distance = actor->GetPosition().GetDistance(player->GetPosition());
        auto currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();

        constexpr float minFleeTime = 5.0f / 360.f;
        constexpr float maxFleeTime = 20.0f / 360.f;

        constexpr float safeDistance = 500.0f;

        const bool minTimeout = (currentTime - state.fleeStartTime) >= minFleeTime;
        const bool timeout = (currentTime - state.fleeStartTime) >= maxFleeTime;

        const bool escaped = distance >= safeDistance;

        if ((escaped && minTimeout) || timeout)
          Systems::Yield::EnterCower(actor);

        break;
      }

      case YieldState::Cower: {

        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) return;

        auto distance = actor->GetPosition().GetDistance(player->GetPosition());
        auto currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();

        constexpr float abandonTime = 40.0f / 360.0f;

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

        if (distance >= 12000.0f)
          Systems::Yield::StopYield(actor);

        break;
      }
    }
  }
}
