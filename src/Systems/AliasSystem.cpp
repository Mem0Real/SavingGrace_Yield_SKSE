#include "pch.h"

#include "Systems/AliasSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"

namespace SG::Systems::Alias {
  namespace {
    inline constexpr uint32_t kMaxAliases = 32;

    std::array<RE::BGSRefAlias*, kMaxAliases> aliases;
    std::bitset<kMaxAliases> occupied;
  }

  bool Initialize() {
    auto* handler = RE::TESDataHandler::GetSingleton();
    if (!handler) return false;

    auto* quest = handler->LookupForm<RE::TESQuest>(0x3DE1, "SavingGrace_Yield_Framework.esp");
    if (!quest) {
      logger::critical("Quest couldn\'t be initialized");
      return false;
    }

    for (uint32_t i = 0; i < kMaxAliases; i++) {

      aliases[i] = skyrim_cast<RE::BGSRefAlias*>(quest->aliases[i]);
      if (!aliases[i]) return false;
    }

    logger::info("Quest alias initialization complete.");

    return true;
  }

  bool Assign(RE::Actor* actor) {
    if (!actor) return false;

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return false;

    for (uint32_t i = 0; i < kMaxAliases; i++) {
      if (occupied.test(i)) continue;

      auto* alias = aliases[i];
      if (!alias) continue;

      alias->ForceRefTo(actor);
      occupied.set(i);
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

    auto* alias = aliases[state->aliasIndex];
    if (alias) alias->ForceRefTo(nullptr);

    occupied.reset(state->aliasIndex);
    state->aliasIndex = UINT32_MAX;
  }

  RE::BGSRefAlias* GetAlias(uint32_t index) {
    if (index >= kMaxAliases) return nullptr;

    return aliases[index];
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
    logger::info("Alias reset begun.");

    for (auto* alias : aliases) {
      if (alias) alias->ForceRefTo(nullptr);
    }
    occupied.reset();

    logger::info("Alias reset end");
  }
}
