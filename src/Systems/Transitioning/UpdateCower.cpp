#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Config/Settings.h"

namespace SG::Systems::Yield {
  void UpdateCower(RE::Actor* actor, ActorState& state, float now) {
    if (!actor) return;

    // Timer for initial delay before cower
    if (now < state.nextStateTime) return;

    // Small delay to prevent cower animation bug
    if (!state.cowerStarted && now >= state.nextStateTime){
      actor->NotifyAnimationGraph("IdleCowering");

      state.cowerStarted = true;

      state.nextStateTime = now + SG::Config::Settings::Get().GetCowerDuration();
      state.nextUpdateTime = state.nextStateTime;
      return;
    }

    EnterRecover(actor);
  }
}
