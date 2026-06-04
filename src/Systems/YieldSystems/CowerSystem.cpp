
#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Data/SharedData.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanupSystem.h"
#include "Systems/DelaySystem.h"
#include "Systems/YieldPackage.h"

namespace SG::Systems::Yield {
  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    logger::info("Entered Cower State.");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;
    state->yieldState = YieldState::Cower;

    actor->InitiateDoNothingPackage();

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.set(RE::Actor::BOOL_FLAGS::kMovementBlocked);

    auto* player = RE::PlayerCharacter::GetSingleton();

    if (player) YieldPackage::InjectCowerPackage(actor, player);
    else actor->InitiateDoNothingPackage();    // fallback

    actor->EvaluatePackage(true, true);

    // Two ways to exit from cower. 1) Through Interaction system, 2) Timeout
    // 2* Abandon timeout: auto-recover if no player interact
    Delayed(actor->GetHandle(), YieldData::k_CowerTimeout, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;

      auto* st = Registry::RuntimeCache::FindActorState(actorPtr);
      if (!st || st->yieldState != YieldState::Cower) return;
      if (st->playerInteracted) return;

      logger::info("Cower timeout for {} auto-recovering", actorPtr->GetName());
      EnterRecover(actorPtr);
    });
  }
}
