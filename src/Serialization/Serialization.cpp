#include "pch.h"

#include "Serialization/Serialization.h"

#include "AI/ActorFilter.h"
#include "Data/ActorState.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Utils/GameTime.h"

namespace {
  constexpr std::uint32_t kRecordType = 'YLDS';   // Yield State
  constexpr std::uint32_t kVersion = 1;
}

namespace SG::Serialization {
  struct SavedActorState {
    RE::FormID formID;

    std::uint8_t yieldState;
    std::uint8_t postYieldHits;

    bool playerInteracted;

   float stateStartTime { 0.0f };
   float nextStateTime { 0.0f };
   float nextUpdateTime { 0.0f };
  };

  void Save(SKSE::SerializationInterface* intfc) {
    auto& states = Registry::RuntimeCache::GetActorStates();

    // save current time
    float saveGameTime = Utils::GameTime::Now();
    if (!intfc->OpenRecord(kRecordType, kVersion)) {
      logger::error("Failed to open serialization record");
      return;
    }

    if (!intfc->WriteRecordData(saveGameTime)) {
      logger::error("Failed to write save game time");
      return;
    }

    // no of active yielded actors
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
      if (state.yieldState == YieldState::None)
        continue;

      SavedActorState data {
        formID,
        static_cast<std::uint8_t>(state.yieldState),
        state.postYieldHits,
        state.playerInteracted,
        state.stateStartTime,
        state.nextStateTime,
        state.nextUpdateTime,
      };

      if (!intfc->WriteRecordData(data)) {
        logger::error("Failed to write actor data.");
        return;
      }
    }
  }

  void Load(SKSE::SerializationInterface* intfc) {
    Registry::RuntimeCache::Clear();

    std::uint32_t type;
    std::uint32_t version;
    std::uint32_t length;

    while (intfc->GetNextRecordInfo(type, version, length)) {
      if (type != kRecordType) continue;

      if (version != kVersion) {
        logger::warn("Unsupported serialization version {}", version);
        continue;
      }

      float saveGameTime;
      if (!intfc->ReadRecordData(saveGameTime))
        return;

      std::uint32_t count;
      if (!intfc->ReadRecordData(count))
        return;

      float nowGameTime = Utils::GameTime::Now();
      float timeDelta = nowGameTime - saveGameTime;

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

        // Restore actor states
        state->yieldState = static_cast<YieldState>(data.yieldState);
        state->postYieldHits = data.postYieldHits;
        state->playerInteracted = data.playerInteracted;

        // Adjust time between save & load
        state->stateStartTime = data.stateStartTime + timeDelta;
        state->nextStateTime = data.nextStateTime + timeDelta;
        state->nextUpdateTime = data.nextUpdateTime > 0.0f ?
          data.nextUpdateTime + timeDelta :
          0.0f;
      }
    }
  }

  void Revert(SKSE::SerializationInterface*) {
    Registry::RuntimeCache::Clear();
  }

  void Register() {
    auto* serialization = SKSE::GetSerializationInterface();

    serialization->SetUniqueID('SGYD');
    serialization->SetSaveCallback(Save);
    serialization->SetLoadCallback(Load);
    serialization->SetRevertCallback(Revert);
  }
}
