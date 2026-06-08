#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Data/SharedData.h"

namespace SG::Systems::Yield {
  void UpdateCower(RE::Actor* actor, ActorState& state, float now) {
    if (!actor) return;

    // Timer for initial delay before cower
    if (now < state.nextStateTime) return;

    // Small delay to prevent cower animation bug
    if (!state.cowerStarted && now >= state.nextStateTime){
      actor->NotifyAnimationGraph("IdleCowering");

      state.cowerStarted = true;

      state.nextStateTime = now + YieldData::k_cowerDuration;
      state.nextUpdateTime = state.nextStateTime;
      return;
    }

    EnterRecover(actor);
  }
}
