#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Config/Settings.h"

namespace SG::Systems::Yield {
  void UpdateFlee(RE::Actor* actor, ActorState& state, float now) {
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player) return;

    const float distance = actor->GetPosition().GetDistance(player->GetPosition());

    const bool farEnough = distance >= SG::Config::Settings::Get().GetSafeDistance();

    const bool minElapsed = now >= state.nextStateTime;

    const bool maxElapsed =
      now >= (state.stateStartTime + SG::Config::Settings::Get().maxFleeDuration);

    if ((farEnough && minElapsed) || maxElapsed)
      EnterCower(actor);
  }
}
