#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Data/YieldType.h"
#include "Config/Settings.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Yield {
  void EnterFlee(RE::Actor* actor) {
    // if (!actor) return;

    auto& cfg = SG::Config::Settings::Get();

    logger::info("Entered Flee State.");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->yieldState = YieldState::Flee;

    float dist = cfg.GetFleeDistance();
    auto* player = RE::PlayerCharacter::GetSingleton();
    actor->InitiateFlee(
      player,
      false,
      true,
      false,
      nullptr,
      nullptr,
      dist * 0.5f,   // a_fleeFromDist — half of preset distance
      dist            // a_fleeToDist
    );

    logger::info("{} fleeDistance: {}", actor->GetName(), dist);

    // Officially in flee state: Next start the timer for cower
    auto now = Utils::GameTime::Now();
    state->stateStartTime = now;
    state->nextStateTime = now + cfg.GetMinFleeDuration();
    state->nextUpdateTime = 0.0f;
  }
}
