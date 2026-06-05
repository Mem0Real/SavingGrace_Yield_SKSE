#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Data/SharedData.h"

namespace SG::Systems::Yield {
  void UpdateFlee(RE::Actor* actor, ActorState& state, float now) {
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player) return;

    const float distance = actor->GetPosition().GetDistance(player->GetPosition());

    const bool farEnough = distance >= YieldData::k_safeDistance;

    const bool minElapsed = now >= state.nextStateTime;

    const bool maxElapsed =
      now >= (state.stateStartTime + YieldData::k_maxFleeDuration);

    if ((farEnough && minElapsed) || maxElapsed)
      EnterCower(actor);
  }
}
