#include "pch.h"

#include "Config/Settings.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanUpSystem.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Yield {
  void GetUp(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    state->yieldState = YieldState::GetUp;

    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);

    CleanUp::Animation(actor);

    // Register timer to transition to Flee state
    auto now = Utils::GameTime::Now();
    state->stateStartTime = now;
    state->nextStateTime = now + SG::Config::Settings::Get().getUpDuration;
    state->nextUpdateTime = state->nextStateTime;
  }
}
