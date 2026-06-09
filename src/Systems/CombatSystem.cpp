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

    auto* combatCtrl = actor->GetActorRuntimeData().combatController;
    if (combatCtrl) {
        combatCtrl->stoppedCombat = true;
        combatCtrl->ignoringCombat = true;
    }

    if (auto* processLists = RE::ProcessLists::GetSingleton()) {
      processLists->StopCombatAndAlarmOnActor(actor, true);
    }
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

      processLists->StopCombatAndAlarmOnActor(actor, true);
      StopCombat(actor);

      actor->EvaluatePackage(true, true);
    }
  }
  void PacifyOwnedMinions(RE::Actor* yieldingActor) {
    if (!yieldingActor) return;

    auto* processLists = RE::ProcessLists::GetSingleton();
    if (!processLists) return;

    // Look for all nearby actors to see if they have commanding actor
    for (auto& handle : processLists->highActorHandles) {
      auto ref = handle.get().get();
      auto* actor = ref ? ref->As<RE::Actor>() : nullptr;

      if (!actor || actor == yieldingActor)
        continue;

      auto* process = actor->GetActorRuntimeData().currentProcess;
      if (!process) continue;

      auto ownerHandle = process->GetCommandingActor();
      auto owner = ownerHandle.get().get();

      if (owner != yieldingActor)
        continue;
      processLists->StopCombatAndAlarmOnActor(yieldingActor, true);

      logger::info("Pacify {}\'s minion {}",owner->GetName(), actor->GetName());

      StopCombat(actor);
      processLists->StopCombatAndAlarmOnActor(actor, true);

      actor->InitiateDoNothingPackage();
      actor->EvaluatePackage(true, true);

      logger::info("Wolf InCombat {}", actor->IsInCombat());
      logger::info("Owner InCombat {}", owner->IsInCombat());
    }
  }
}
