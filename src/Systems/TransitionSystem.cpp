#include "pch.h"

#include "Systems/TransitionSystem.h"

#include "Data/ActorState.h"
#include "Data/YieldType.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Yield {
  void UpdateBleedout(RE::Actor* actor, ActorState& state, float now);
  void UpdateGetUp(RE::Actor* actor, ActorState& state, float now);
  void UpdateFlee(RE::Actor* actor, ActorState& state, float now);
  void UpdateCower(RE::Actor* actor, ActorState& state, float now);
  void UpdateRecover(RE::Actor* actor, ActorState& state, float now);
}

namespace SG::Systems::Transition {
  void Update(RE::Actor* actor, ActorState& state) {
    const float now = Utils::GameTime::Now();

    switch (state.yieldState) {

      case YieldState::Bleedout:
        Yield::UpdateBleedout(actor, state, now);
        break;

      case YieldState::GetUp:
        Yield::UpdateGetUp(actor, state, now);
        break;

      case YieldState::Flee:
        Yield::UpdateFlee(actor, state, now);
        break;

      case YieldState::Cower:
        Yield::UpdateCower(actor, state, now);
        break;

      case YieldState::Recover:
        Yield::UpdateRecover(actor, state, now);
        break;

      default:
        break;
    }
  }
}
