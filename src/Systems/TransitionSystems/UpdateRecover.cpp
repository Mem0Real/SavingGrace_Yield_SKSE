#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Data/SharedData.h"
#include "Data/YieldType.h"

namespace SG::Systems::Yield {
  void UpdateRecover(RE::Actor* actor, ActorState& state, float now) {
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player) return;

    const float distance = actor->GetPosition().GetDistance(player->GetPosition());

    const bool farEnough = distance >= YieldData::k_recoverDistance;

    const bool timeout = now >= state.nextStateTime;

    if (!farEnough && !timeout) return;

    state.yieldState = YieldState::Finished;
  }
}
