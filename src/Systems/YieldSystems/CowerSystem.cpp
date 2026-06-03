
#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Data/SharedData.h"
#include "Registry/RuntimeCache.h"
#include "Systems/DelaySystem.h"

namespace SG::Systems::Yield {
  void EnterCower(RE::Actor* actor) {
    if (!actor) return;

    logger::info("Entered Cower State.");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;
    state->yieldState = YieldState::Cower;

    // Stop fleeing, block movement
    actor->InitiateDoNothingPackage();

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.set(RE::Actor::BOOL_FLAGS::kMovementBlocked);

    // actor->EvaluatePackage(true, true);
    actor->NotifyAnimationGraph("IdleCowering");
    actor->SetActivationBlocked(false);

    auto* player = RE::PlayerCharacter::GetSingleton();
    if (player)
      player->UpdateCrosshairs();

    // Abandon timeout: auto-recover if no player interact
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
