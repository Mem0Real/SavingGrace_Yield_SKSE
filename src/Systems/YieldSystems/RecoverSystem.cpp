#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Data/SharedData.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanUpSystem.h"
// #include "Systems/DelaySystem.h"
#include "Systems/YieldPackage.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Yield {
  void EnterRecover(RE::Actor* actor) {
    if (!actor) return;

    logger::info("Entered Recover State.");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;
    state->yieldState = YieldState::Recover;

    CleanUp::Animation(actor);
    CleanUp::Flags(actor);
    Combat::StopCombat(actor);

    // 2sec delay to bypass inventory acess on confiscate
    // Delayed(actor->GetHandle(), 2.f, [](RE::Actor* actorPtr) {
    // CleanUp::UIElements(actor); // Re-enable activation
    // });

    // actor->EvaluatePackage(true, true);

    /* Recover is different for the two categories
      1. If NPC Guard/Essential/Protected... reset their state and continue what they were doing
      2. If Generic npcs like bandits, forsworn,... , run away for a while then disapper or fight
      */

    // Named NPCs / Guards
    if (actor->GetActorBase()->IsUnique() || actor->IsGuard()) {
      // CleanUp::Actor(actor);
      logger::info("{} recovered to normal life.", actor->GetName());

      state->yieldState = YieldState::Finished;    // Remove from yield system
      return;
    }

    auto* player = RE::PlayerCharacter::GetSingleton();
    actor->InitiateFlee(
      player,        // a_fleeRef: flee FROM player
      false,         // a_runOnce: false so they keep fleeing
      true,          // a_knows: they know about the threat
      false,         // a_combatMode: not while in combat
      nullptr,       // a_cell: auto-detect
      nullptr,       // a_ref: auto-detect
      5000.0f,        // a_fleeFromDist
      10000.0f       // a_fleeToDist: flee far away
    );

    // Register time to transition to exit/deletion state
    auto now = Utils::GameTime::Now();
    state->stateStartTime = now;
    state->nextStateTime = now + YieldData::k_recoverDuration;
    state->nextUpdateTime = 0.0f;
  }
}
