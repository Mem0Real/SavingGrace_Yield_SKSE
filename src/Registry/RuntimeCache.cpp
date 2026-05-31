#include "pch.h"

#include "Registry/RuntimeCache.h"
#include "Data/ActorState.h"

namespace SG::Registry{
  ActorState* RuntimeCache::GetOrCreateActorState(RE::Actor* actor) {
    if (!actor) return nullptr;

    const RE::FormID formID = actor->GetFormID();

    {
      std::shared_lock lock(actorStateLock);

      auto it = actorStates.find(formID);

      if (it != actorStates.end())
        return &it->second;
    }

    {
      std::unique_lock lock(actorStateLock);

      auto [it, inserted] = actorStates.try_emplace(formID);

      if (inserted)
        logger::info("Created ActorState: {} {:08X}",
          actor->GetName(),
          formID
        );

      return &it->second;
    }
  }

  ActorState* RuntimeCache::FindActorState(RE::Actor* actor) {
    if (!actor) return nullptr;

    std::shared_lock lock(actorStateLock);

    auto it = actorStates.find(actor->GetFormID());

    return it != actorStates.end() ? &it->second : nullptr;
  }

  std::unordered_map<RE::FormID, ActorState>& RuntimeCache::GetActorStates() {
    return actorStates;
  }

  bool RuntimeCache::HasActorState(RE::Actor* actor) {
    if (!actor) return false;

    std::shared_lock lock(actorStateLock);

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return false;

    return state->actorState != YieldState::None;
  }

  void RuntimeCache::ResetState(RE::Actor* actor) {
    if (!actor) return;

    auto* state = FindActorState(actor);
    if (!state) return;

    state->nextStateGameTime = 0.0f;
    state->fleeStartTime = 0.0f;
    state->cowerStartTime = 0.0f;

    // state->playerInteracted = false;
  }

  void RuntimeCache::RestoreState(RE::FormID formID, const ActorState& state) {
    std::unique_lock lock(actorStateLock);

    actorStates[formID] = state;
  }

  void RuntimeCache::RemoveActorState(RE::Actor* actor) {
    if (!actor) return;

    std::unique_lock lock(actorStateLock);

    actorStates.erase(actor->GetFormID());
  }

  void RuntimeCache::Clear() {
    std::unique_lock lock(actorStateLock);

    actorStates.clear();
  }
}
