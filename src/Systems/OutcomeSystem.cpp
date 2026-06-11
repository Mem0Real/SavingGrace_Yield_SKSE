#include "pch.h"

#include "Systems/OutcomeSystem.h"

#include "Data/YieldType.h"
#include "Data/SharedData.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanUpSystem.h"
#include "Systems/CombatSystem.h"
#include "Systems/YieldSystem.h"

namespace SG::Systems::Outcome {
  void Spare(RE::Actor* actor) {
    if (!actor) return;

    Combat::FlushNearbyCombat(actor);
    Yield::EnterRecover(actor);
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
    }

    SKSE::GetTaskInterface()->AddTask([handle = actor->GetHandle(), itemsToRemove]() {
      auto actorPtr = handle.get().get();

      CleanUp::UIElements(actorPtr);
      Combat::FlushNearbyCombat(actorPtr);
      Yield::EnterRecover(actorPtr);

      for (const auto& entry: itemsToRemove) {
        RE::SendHUDMessage::ShowInventoryChangeMessage(
          entry.item,
          entry.count,
          true,
          true
        );
      }
    });
  }

  void Execute(RE::Actor* actor) {
    if (!actor) return;

    SKSE::GetTaskInterface()->AddTask([handle = actor->GetHandle()]() {
      auto actorPtr = handle.get().get();

      auto* player = RE::PlayerCharacter::GetSingleton();
      if (player) player->UpdateCrosshairs();

      CleanUp::Actor(actorPtr);
      CleanUp::Flags(actorPtr);
      CleanUp::UIElements(actorPtr);

      actorPtr->KillImpl(RE::PlayerCharacter::GetSingleton(), 10000.0f, true, false);
    });
  }
}
