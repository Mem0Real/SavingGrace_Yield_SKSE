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

    // Block activation system if bleeding, fleeing or cowering
    actor->SetActivationBlocked(state.actorState != YieldState::None && state.actorState != YieldState::Recover);


    switch(state.actorState) {
      case YieldState::None:
        break;

      case YieldState::Bleedout: {

        auto currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();
        if (currentTime < state.nextStateGameTime)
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

        // If both minDistance & minTime or normal timeout
        if ((escaped && minTimeout) || timeout)
          Systems::Yield::EnterCower(actor);

        break;
      }

      case YieldState::Cower: {

        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) return;

        auto distance = actor->GetPosition().GetDistance(player->GetPosition());
        auto currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();

        float abandonTime = 20.f / 360.0f;
        float minDistance = 4000.f;

        bool playerGone = distance >= minDistance;
        bool timeout = (currentTime - state.cowerStartTime) >= abandonTime;

        if (playerGone || timeout)
          Systems::Yield::EnterRecovery(actor);

        break;
      }

      case YieldState::Recover: {

        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) return;

        auto distance = actor->GetPosition().GetDistance(player->GetPosition());

        if (distance >= 2000.0f) {
          logger::info("Finished Recovery.");
          Systems::Yield::StopYield(actor);
        }

        break;
      }
    }
  }
}
