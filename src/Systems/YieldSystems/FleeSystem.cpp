#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/ActorState.h"
#include "Data/YieldType.h"
#include "Config/Settings.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanUpSystem.h"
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

    auto* player = RE::PlayerCharacter::GetSingleton();
    actor->InitiateFlee(
      player,        // a_fleeRef: flee FROM player
      false,         // a_runOnce: false so they keep fleeing
      true,          // a_knows: they know about the threat
      false,         // a_combatMode: not while in combat
      nullptr,       // a_cell: auto-detect
      nullptr,       // a_ref: auto-detect
      cfg.GetFleeDistances().first,  // a_fleeFromDist
      cfg.GetFleeDistances().second  // a_fleeToDist: flee far away
    );

    logger::info("{} fleeFrom: {}, fleeDist: {}", actor->GetName(), cfg.GetFleeDistances().first, cfg.GetFleeDistances().second);

    // [RISKY]
    // actor->EvaluatePackage(true, true);

    // Combat::StopCombat(actor);
    // auto* processLists = RE::ProcessLists::GetSingleton();

    // if (processLists)
    //   processLists->StopCombatAndAlarmOnActor(actor, true);

    // Officially in flee state: Next start the timer for cower
    auto now = Utils::GameTime::Now();
    state->stateStartTime = now;
    state->nextStateTime = now + cfg.GetMinFleeDuration();
    state->nextUpdateTime = 0.0f;
  }
}
