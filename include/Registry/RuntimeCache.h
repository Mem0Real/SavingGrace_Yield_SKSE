#pragma once

#include "Data/ActorState.h"

#include <shared_mutex>
#include <unordered_map>

namespace RE {
  class Actor;
}

namespace SG::Registry {
  class RuntimeCache {
    public:
      static ActorState* GetOrCreateActorState(RE::Actor* actor);
      static ActorState* FindActorState(RE::Actor* actor);

      static std::unordered_map<RE::FormID, ActorState>& GetActorStates();

      static bool HasActorState(RE::Actor* actor);
      static void RemoveActorState(RE::Actor* actor);

      static void ResetState(RE::Actor* actor);
      static void Clear();

      static void RestoreState(RE::FormID formID, const ActorState& state);

      template <class Fn>
      static void ForEachActorState(Fn&& fn) {
        std::shared_lock lock(actorStateLock);

        for (auto& [formID, state] : actorStates) {

          auto* actor = RE::TESForm::LookupByID<RE::Actor>(formID);
          if (!actor) continue;

          fn(actor, state);
        }
      }

    private:
      static inline std::unordered_map<RE::FormID, ActorState> actorStates;
      static inline std::shared_mutex actorStateLock;
  };
}
