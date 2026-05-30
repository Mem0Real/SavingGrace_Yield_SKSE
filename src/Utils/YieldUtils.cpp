#include "pch.h"

#include "Utils/YieldUtils.h"

#include "AI/ActorFilter.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"

namespace SG::Utils::YieldUtils {
  bool IsYieldedState(YieldState state) {
    switch (state) {
      case YieldState::Bleedout:
      case YieldState::Flee:
      case YieldState::Cower:
      case YieldState::Recover:
      return true;

      default:
      return false;
    }
  }

  bool IsYielded(RE::Actor* actor) {
    auto* state = Registry::RuntimeCache::GetActorState(actor);
    return state && IsYieldedState(state->actorState);
  }

  bool IsYieldedGuard(RE::Actor* actor) {
    return IsYielded(actor) && AI::IsGuard(actor);
  }

  bool IsPlayerOrFollower(RE::Actor* actor) {
    return actor == RE::PlayerCharacter::GetSingleton() || actor->IsPlayerTeammate();
  }
}
