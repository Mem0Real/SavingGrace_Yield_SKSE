#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Data/SharedData.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanupSystem.h"
#include "Systems/DelaySystem.h"
#include "Systems/YieldPackage.h"

namespace SG::Systems::Yield {
  void EnterRecover(RE::Actor* actor) {
    if (!actor) return;

    logger::info("Entered Recover State.");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;
    state->yieldState = YieldState::Recover;

    Systems::Cleanup::Animation(actor);
    Systems::Cleanup::Flags(actor);
    Systems::Combat::StopCombat(actor);

    // 2sec delay to bypass inventory acess on confiscate
    Delayed(actor->GetHandle(), 2.f, [](RE::Actor* actorPtr) {
      Systems::Cleanup::UIElements(actorPtr); // Re-enable activation
    });

    actor->EvaluatePackage(true, true);

    /* Recover is different for the two categories
      1. If NPC Guard/Essential/Protected... reset their state and continue what they were doing
      2. If Generic npcs like bandits, forsworn,... , run away for a while then disapper or fight
    */

    // Named NPCs / Guards: resume normal life
    if (actor->GetActorBase()->IsUnique() || actor->IsGuard()) {
      Systems::Cleanup::Actor(actor);
      logger::info("{} recovered to normal life.", actor->GetName());
      return;
    }

    // Generic NPCs: thank player then travel away [HAVENT IMPLEMENTED]
    // Brief delay to let the EvaluatePackage settle, then flee
    Delayed(actor->GetHandle(), YieldData::k_HighFiveDelay, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;

      auto* st = Registry::RuntimeCache::FindActorState(actorPtr);
      if (!st || st->yieldState != YieldState::Recover) return;

      auto* player = RE::PlayerCharacter::GetSingleton();
      if (!player) return;

      YieldPackage::InjectRecoverPackage(actorPtr, player);
      actorPtr->EvaluatePackage(true, true);

      // After running for a while, disappear
      Delayed(actorPtr->GetHandle(), YieldData::k_RecoverDuration, [](RE::Actor* actor2) {
        if (!actor2) return;

        auto* st2 = Registry::RuntimeCache::FindActorState(actor2);
        if (!st2 || st2->yieldState != YieldState::Recover) return;

        auto* plyr = RE::PlayerCharacter::GetSingleton();
        if (!plyr) {
          actor2->Disable();
          return;
        }

        // Check distance after homie running for a while
        float distance = actor2->GetPosition().GetDistance(plyr->GetPosition());
        constexpr float k_MinDistance = 500.f;

        // If player follows npc to the end, he will turn aggressive again
        if (distance < k_MinDistance) {
          Systems::Cleanup::Animation(actor2);
          EnterLastStand(actor2);
        } else {
          logger::info("{} fled and ws disabled", actor2->GetName());
          actor2->Disable();
        }
      });
    });
  }
}
