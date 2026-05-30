#include "pch.h"

#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Combat {
  void StartCombat(RE::Actor* actor) {
    if (!actor) return;

    actor->UpdateCombat();
  }

  void StopCombat(RE::Actor* actor) {
    if (!actor) return;

    actor->StopCombat();
    actor->StopAlarmOnActor();
  }

  void FlushNearbyCombat(RE::Actor* target) {
    if (!target) return;

    auto* processLists = RE::ProcessLists::GetSingleton();
    if (!processLists) return;

    for (auto& handle : processLists->highActorHandles) {
      auto ref = handle.get().get();
      auto* actor = ref ? ref->As<RE::Actor>() : nullptr;

      if (!actor || actor == target)
        continue;

      RE::Actor* currentTarget = nullptr;

      if (auto targetHandle = actor->GetActorRuntimeData().currentCombatTarget)
        currentTarget = targetHandle.get().get();

      // If they aren't actively targeting the yielded NPC, skip
      if (currentTarget != target) continue;

      StopCombat(actor);
      actor->EvaluatePackage(true);
    }
  }
}
