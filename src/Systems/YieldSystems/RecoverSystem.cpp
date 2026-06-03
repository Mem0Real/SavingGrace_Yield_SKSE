#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Data/SharedData.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanupSystem.h"
#include "Systems/DelaySystem.h"

namespace SG::Systems::Yield {
  void EnterRecover(RE::Actor* actor) {
    if (!actor) return;

    logger::info("Entered Recover State.");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;
    state->yieldState = YieldState::Recover;

    // Clear all yield flags
    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
    flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);
    actor->SetActivationBlocked(false);

    actor->NotifyAnimationGraph("BleedoutStop");
    actor->NotifyAnimationGraph("IdleDefaultActorState");

    // Unblock activation, re-enable default AI
    actor->EvaluatePackage(true, true);

    // Named NPCs / Guards: resume normal life
    if (actor->GetActorBase()->IsUnique() || actor->IsGuard()) {
      actor->SetActivationBlocked(false);
      actor->EvaluatePackage(true, true);

      state->yieldState = YieldState::Finished;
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

      YieldData::BuildFleePackage(actorPtr, player);
      actorPtr->EvaluatePackage(true);

      logger::info("EnterRecover: EvP done for {}", actorPtr->GetName());

      // After running for a while, disappear
      Delayed(actorPtr->GetHandle(), YieldData::k_RecoverDuration, [](RE::Actor* actor2) {
        if (!actor2) return;

        auto* st2 = Registry::RuntimeCache::FindActorState(actor2);
        if (!st2 || st2->yieldState != YieldState::Recover) return;

        auto* plyr = RE::PlayerCharacter::GetSingleton();
        if (!plyr) {
          actor2->Disable();
          st2->yieldState = YieldState::Finished;
          return;
        }

        // Check distance after homie running for a while
        float distance = actor2->GetPosition().GetDistance(plyr->GetPosition());
        constexpr float k_MinDistance = 10000.f;

        // If player follows npc to the end, he will turn aggressive again
        if (distance < k_MinDistance) {
          Systems::Cleanup::Animation(actor2);
          EnterLastStand(actor2);
        } else {

          logger::info("{} fled and ws disabled", actor2->GetName());

          actor2->Disable();
          st2->yieldState = YieldState::Finished;
        }
      });
    });
  }
}
