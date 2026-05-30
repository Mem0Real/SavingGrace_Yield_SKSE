#include "pch.h"

#include "Registry/RuntimeCache.h"
#include "Data/ActorState.h"

namespace SG::Registry{
  ActorState* RuntimeCache::GetActorState(RE::Actor* actor) {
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
      return &actorStates.try_emplace(formID).first->second;
    }
  }

  std::unordered_map<RE::FormID, ActorState>& RuntimeCache::GetActorStates() {
    return actorStates;
  }

  bool RuntimeCache::HasActorState(RE::Actor* actor) {
    if (!actor) return false;

    std::shared_lock lock(actorStateLock);

    return actorStates.contains(actor->GetFormID());
  }

  void RuntimeCache::ResetState(RE::Actor* actor) {
    if (!actor) return;

    auto* state = GetActorState(actor);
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
