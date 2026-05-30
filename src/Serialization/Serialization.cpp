#include "pch.h"

#include "Serialization/Serialization.h"

#include "Registry/RuntimeCache.h"
#include "Data/ActorState.h"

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

  static void Save(SKSE::SerializationInterface* intfc) {
    auto& states = Registry::RuntimeCache::GetActorStates();

    std::uint32_t count = static_cast<std::uint32_t>(states.size());

    intfc->OpenRecord(kRecordType, kVersion);
    intfc->WriteRecordData(count);

    for (auto& [formID, state] : states) {
      SavedActorState data {
        formID,
        static_cast<std::uint8_t>(state.actorState),
        state.postYieldHits,
        state.fleeChaseTicks,
        state.playerInteracted,
        state.nextStateGameTime,
        state.fleeStartTime,
        state.cowerStartTime
      };

      intfc->WriteRecordData(data);
    }

    logger::info("Saved {} yielded actors", count);
  }

  static void Load(SKSE::SerializationInterface* intfc) {
    Registry::RuntimeCache::Clear();

    std::uint32_t type;
    std::uint32_t version;
    std::uint32_t length;

    while (intfc->GetNextRecordInfo(type, version, length)) {
      if (type != kRecordType) continue;

      std::uint32_t count;

      intfc->ReadRecordData(count);

      for (std::uint32_t i = 0; i < count; i++) {
        SavedActorState data;

        intfc->ReadRecordData(data);

        RE::FormID resolvedFormID;

        if (!intfc->ResolvedFormID(data.formID, resolvedFormID))
          continue;

        auto* actor = RE::TESForm::LookupByID<RE::Actor>(resolvedFormID);
        if (!actor) continue;

        auto* state = Registry::RuntimeCache::GetActorState(actor);

        state->actorState = static_cast<YieldState>(data.yieldState);
        state->postYieldHits = data.postYieldHits;
        state->fleeChaseTicks = data.fleeTChaseTicks;
        state->playerInteracted = data.playerInteracted;
        state->nextStateGameTime = data.nextStateGameTime;
        state->fleeStartTime = data.fleseStartTime;
        state->cowerStartTime = data.cowerStartTime;
      }
    }

    logger::info("Loaded actor states");
  }


  void Register() {
    auto* serialization = SKSE::GetSerializationInterface();

    serialization->SetUniqueID('SGYD');
    serialization->SetSaveCallback(Save);
    serialization->SetLoadCallback(Load);

    logger::info("Serialization Registered.");
  }
}
