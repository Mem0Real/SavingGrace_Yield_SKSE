#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Config/Settings.h"
#include "Data/YieldType.h"

#include "Systems/YieldSystem.h"

namespace SG::Systems::Yield {
  void UpdateRecover(RE::Actor* actor, ActorState& state, float now) {
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player) return;

    const float distance = actor->GetPosition().GetDistance(player->GetPosition());

    const bool farEnough = distance >= SG::Config::Settings::Get().GetRecoverDistance();

    const bool timeout = now >= state.nextStateTime;

    if (!farEnough && !timeout) return;

    // If player is close to npc(restart recovery flee)
    if (timeout && !farEnough) {
      state.stateStartTime = now;
      state.nextStateTime = now + SG::Config::Settings::Get().GetRecoverDuration() / 2;
      state.nextUpdateTime = state.nextStateTime;

      return;
    }

    Exit(actor);
  }
}
