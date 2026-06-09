
#include "pch.h"

#include "Systems/YieldSystem.h"

#include "Data/YieldType.h"
#include "Config/Settings.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanUpSystem.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Yield {
  void EnterCower(RE::Actor* actor) {
    // if (!actor) return;

    logger::info("Entered Cower State.");

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->yieldState = YieldState::Cower;

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.set(RE::Actor::BOOL_FLAGS::kMovementBlocked);

    actor->InitiateDoNothingPackage();
    actor->NotifyAnimationGraph("IdleCowering");

    // Register timer to transition to Recover state
    auto now = Utils::GameTime::Now();
    state->stateStartTime = now;
    state->nextStateTime = now + SG::Config::Settings::Get().cowerDelay;

    state->nextUpdateTime = state->nextStateTime;
  }
}
