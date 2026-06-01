#include "pch.h"

#include "Serialization/Serialization.h"

#include "AI/ActorFilter.h"
#include "Data/ActorState.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/AliasSystem.h"
#include "Systems/SchedulerSystem.h"

namespace {
  constexpr std::uint32_t kRecordType = 'YLDS';   // Yield State
  constexpr std::uint32_t kVersion = 1;
}

namespace SG::Serialization {
  struct SavedActorState {
    RE::FormID formID;

    std::uint8_t yieldState;
    std::uint8_t fleeChaseTicks;
    std::uint8_t postYieldHits;

    bool playerInteracted;

    float nextStateGameTime;
    float fleeStartTime;
    float cowerStartTime;
  };

  void Save(SKSE::SerializationInterface* intfc) {
    auto& states = Registry::RuntimeCache::GetActorStates();

    std::uint32_t count = static_cast<std::uint32_t>(states.size());

    if (!intfc->OpenRecord(kRecordType, kVersion)){
      logger::error("Failed to open serialization record.");
      return;
    }

    if (!intfc->WriteRecordData(count)) {
      logger::error("Failed to write actor count.");
      return;
    }

    for (auto& [formID, state] : states) {
      if (state.actorState == YieldState::None)
        continue;

      SavedActorState data {
        formID,
        static_cast<std::uint8_t>(state.actorState),
        state.fleeChaseTicks,
        state.postYieldHits,
        state.playerInteracted,
        state.nextStateGameTime,
        state.fleeStartTime,
        state.cowerStartTime
      };

      if (!intfc->WriteRecordData(data)) {
        logger::error("Failed to write actor data.");
        return;
      }
    }
    // logger::info("Saved {} yielded actors", count);
  }

  void Load(SKSE::SerializationInterface* intfc) {
    Registry::RuntimeCache::Clear();

    std::uint32_t type;
    std::uint32_t version;
    std::uint32_t length;

    while (intfc->GetNextRecordInfo(type, version, length)) {
      if (version != kVersion) {
        logger::warn("Unsupported serialization version {}", version);
        continue;
      }

      if (type != kRecordType) continue;

      std::uint32_t count;

      if (!intfc->ReadRecordData(count))
        return;

      for (std::uint32_t i = 0; i < count; i++) {
        SavedActorState data;

        if (!intfc->ReadRecordData(data))
          break;

        RE::FormID resolvedFormID;

        if (!intfc->ResolveFormID(data.formID, resolvedFormID))
          continue;

        auto* actor = RE::TESForm::LookupByID<RE::Actor>(resolvedFormID);
        if (!actor || !AI::IsValidActor(actor)) continue;

        auto* state = Registry::RuntimeCache::GetOrCreateActorState(actor);

        state->actorState = static_cast<YieldState>(data.yieldState);
        state->postYieldHits = data.postYieldHits;
        state->fleeChaseTicks = data.fleeChaseTicks;
        state->playerInteracted = data.playerInteracted;
        state->nextStateGameTime = data.nextStateGameTime;
        state->fleeStartTime = data.fleeStartTime;
        state->cowerStartTime = data.cowerStartTime;
      }
    }
    // logger::info("Loaded actor states");
  }

  void Revert(SKSE::SerializationInterface*) {
    Systems::Scheduler::Stop();

    Systems::Alias::Reset();

    Registry::RuntimeCache::Clear();

    // logger::info("Serialization Reverted.");
  }

  void Register() {
    auto* serialization = SKSE::GetSerializationInterface();

    serialization->SetUniqueID('SGYD');
    serialization->SetSaveCallback(Save);
    serialization->SetLoadCallback(Load);
    serialization->SetRevertCallback(Revert);

    // logger::info("Serialization Registered.");
  }
}
