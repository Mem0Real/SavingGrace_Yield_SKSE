#include "pch.h"

#include "Systems/AliasSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"

namespace SG::Systems::Alias {
  namespace {
    inline constexpr uint32_t kMaxAliases = 32;
  }

  RE::BGSRefAlias* GetAlias(std::uint32_t index) {
    if (index >= kMaxAliases) return nullptr;

    auto* handler = RE::TESDataHandler::GetSingleton();
    if (!handler) return nullptr;

    auto* quest = handler->LookupForm<RE::TESQuest>(
      0x3DE1,
      "SavingGrace_Yield_Framework.esp"
    );

    if (!quest) return nullptr;

    return skyrim_cast<RE::BGSRefAlias*>(
      quest->aliases[index]
    );
  }

  bool Initialize() {
    auto* handler = RE::TESDataHandler::GetSingleton();
    if (!handler)
      return false;

    auto* quest = handler->LookupForm<RE::TESQuest>(
      0x3DE1,
      "SavingGrace_Yield_Framework.esp"
    );

    if (!quest) return false;

    logger::info("Quest alias initialization complete.");
    return true;
  }

  bool Assign(RE::Actor* actor) {
    if (!actor) return false;

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return false;

    for (uint32_t i = 0; i < kMaxAliases; i++) {
      auto* alias = GetAlias(i);
      if (!alias) continue;
      if (alias->GetReference()) continue;

      alias->ForceRefTo(actor);

      state->aliasIndex = i;

      return true;
    }

    return false;
  }

  void Release(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::FindActorState(actor);

    if (!state) return;
    if (state->aliasIndex >= kMaxAliases) return;

    auto* alias = GetAlias(state->aliasIndex);
    if (alias) alias->ForceRefTo(nullptr);

    state->aliasIndex = UINT32_MAX;
  }

  void Restore() {
    Registry::RuntimeCache::ForEachActorState(
      [](RE::Actor* actor, ActorState& state) {
        if (!actor) return;

        if (state.actorState == YieldState::None)
          return;

        Assign(actor);

        actor->EvaluatePackage(true);
      }
    );
  }

  void Reset() {
    for (uint32_t i = 0; i < kMaxAliases; i++) {
      auto* alias = GetAlias(i);

      if (alias)
        alias->ForceRefTo(nullptr);
    }
  }
}
