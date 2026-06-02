#include "pch.h"

#include "Systems/OutcomeSystem.h"

#include "Registry/RuntimeCache.h"
#include "Systems/YieldSystem.h"
#include "Systems/DelaySystem.h"

namespace SG::Systems {
  namespace Outcome {
    void Spare(RE::Actor* actor) {
      if (!actor) return;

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

      Delayed(0.5f, [handle = actor->GetHandle()]() {
        auto* actor = handle.get().get();
        if (!actor) return;


        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        actor->KillImpl(RE::PlayerCharacter::GetSingleton(), 10000.0f, true, false);

        auto* player = RE::PlayerCharacter::GetSingleton();
        if (player) player->UpdateCrosshairs();
      });
    }
  }
}
