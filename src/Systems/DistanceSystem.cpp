#include "pch.h"

#include "Systems/DistanceSystem.h"

namespace SG::Systems::Distance {
  bool IsFarEnough(RE::Actor* actor, float distance) {
    if (!actor) return false;

    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player) return false;

    return actor->GetPosition().GetDistance(
        player->GetPosition()
      ) >= distance;
  }
}
