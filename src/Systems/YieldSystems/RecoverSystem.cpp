#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Config/Settings.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanUpSystem.h"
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
    CleanUp::UIElements(actor);

    /* Recover is different for the two categories
      1. If NPC Guard/Essential/Protected... reset their state and continue what they were doing
      2. If Generic npcs like bandits, forsworn,... , run away for a while then disapper or fight
      */

    // Named NPCs / Guards
    if (actor->GetActorBase()->IsUnique() || actor->IsGuard()) {
      CleanUp::Actor(actor);
      logger::info("{} recovered to normal life.", actor->GetName());

      // actor->SetActivationBlocked(false);
      // state->yieldState = YieldState::Finished;    // Remove from yield system
      return;
    }

    float dist = SG::Config::Settings::Get().GetRecoverDistance();
    auto* player = RE::PlayerCharacter::GetSingleton();
    actor->InitiateFlee(
      player,
      false,
      true,
      false,
      nullptr,
      nullptr,
      dist * 0.5f,
      dist
    );

    // Register time to transition to exit/deletion state
    auto now = Utils::GameTime::Now();
    state->stateStartTime = now;
    state->nextStateTime = now + SG::Config::Settings::Get().GetRecoverDuration();
    state->nextUpdateTime = 0.0f;
  }
}
