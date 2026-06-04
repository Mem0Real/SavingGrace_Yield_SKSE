#include "pch.h"

#include "Systems/OutcomeSystem.h"

#include "Data/YieldType.h"
#include "Data/SharedData.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanupSystem.h"
#include "Systems/DelaySystem.h"
#include "Systems/YieldSystem.h"

namespace SG::Systems::Outcome {
  void Spare(RE::Actor* actor) {
    if (!actor) return;

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return;

    // TODO: Play a 'Thank you' line
    switch (state->yieldState) {
      case YieldState::Bleedout:
        Delayed(actor->GetHandle(), YieldData::k_BleedoutDuration, [](RE::Actor* actorPtr) {
          if (!actorPtr) return;
          actorPtr->NotifyAnimationGraph("BleedoutStop");

          Yield::EnterRecover(actorPtr);
        });
        break;

      case YieldState::Cower:
        Delayed(actor->GetHandle(), YieldData::k_GettingUpDuration, [](RE::Actor* actorPtr) {
          if (!actorPtr) return;
          Cleanup::Animation(actorPtr);
          Yield::EnterRecover(actorPtr);
        });
        break;

      default:
        Yield::EnterRecover(actor);
        break;
    }
  }

  void Confiscate(RE::Actor* actor) {
    if (!actor) return;

    auto* player = RE::PlayerCharacter::GetSingleton();
    if(!player) return;

    const auto inventory = actor->GetInventory();

    struct RemoveData {
      RE::TESBoundObject* item;
      std::uint32_t count;
      RE::InventoryEntryData* data;
    };

    std::vector<RemoveData> itemsToRemove;

    for (const auto& [item, data] : inventory) {
      if (!item) continue;

      if (!item->IsGold() && !item->IsAmmo() && !item->IsWeapon())
        continue;

      RE::InventoryEntryData* entryData = nullptr;

      if (data.second)
        entryData = data.second.get();

      itemsToRemove.emplace_back(item, data.first, entryData);
    }

    for (const auto& entry : itemsToRemove) {
      actor->RemoveItem(
        entry.item,
        entry.count,
        RE::ITEM_REMOVE_REASON::kRemove,
        nullptr,
        player
      );

      RE::SendHUDMessage::ShowInventoryChangeMessage(
        entry.item,
        entry.count,
        true,
        true
      );
    }

    Yield::EnterRecover(actor);
  }

  void Execute(RE::Actor* actor) {
    if (!actor) return;

    Delayed(actor->GetHandle(), 0.2f / 360.f, [](RE::Actor* actorPtr) {
      if (!actorPtr) return;

      actorPtr->KillImpl(RE::PlayerCharacter::GetSingleton(), 10000.0f, true, false);

      auto* player = RE::PlayerCharacter::GetSingleton();
      if (player) player->UpdateCrosshairs();
    });
  }
}
