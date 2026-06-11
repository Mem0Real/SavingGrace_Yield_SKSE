#include "pch.h"

#include "Events/HitEventHandler.h"

#include "AI/ActorFilter.h"
#include "Config/Settings.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanUpSystem.h"
#include "Systems/YieldSystem.h"

namespace SG::Events {
  namespace CleanUp = Systems::CleanUp;
  namespace Yield = Systems::Yield;

  HitEventHandler* HitEventHandler::GetSingleton() {
    static HitEventHandler singleton;
    return std::addressof(singleton);
  }

  RE::BSEventNotifyControl HitEventHandler::ProcessEvent(
    const RE::TESHitEvent* event,
    RE::BSTEventSource<RE::TESHitEvent>*
  ) {
    if (!event) return RE::BSEventNotifyControl::kContinue;

    auto& cfgGlobal = SG::Config::Settings::Get();

    // Detect transition: mod just got disabled — release all tracked actors
    static bool prevModEnabled = true;
    if (!cfgGlobal.modEnabled) {
      if (prevModEnabled) {
        for (auto& [formId, state] : Registry::RuntimeCache::GetActorStates()) {
          auto* actor = RE::TESForm::LookupByID<RE::Actor>(formId);
          if (actor) {
            CleanUp::Flags(actor);
            CleanUp::UIElements(actor, false);
            actor->EvaluatePackage(true, true);
          }
        }
        Registry::RuntimeCache::Clear();
        prevModEnabled = false;
      }
      return RE::BSEventNotifyControl::kContinue;
    }
    prevModEnabled = true;

    auto* aggressor =  event->cause ? event->cause->As<RE::Actor>() : nullptr;
    if (!aggressor) return RE::BSEventNotifyControl::kContinue;

    // If aggressor isn't the pc or companion, skiddadle outta here
    if (!AI::IsPlayerOrFollower(aggressor))
      return RE::BSEventNotifyControl::kContinue;

    // Run multiple checks to validate npc in qn
    auto* target = event->target ? event->target->As<RE::Actor>() : nullptr;
    if (!target || !AI::IsValidActor(target))
      return RE::BSEventNotifyControl::kContinue;

    auto* state = Registry::RuntimeCache::FindActorState(target);

    // Already in the yield system
    if (state && state->yieldState != YieldState::None) {

      state->postYieldHits++;

      if (state->postYieldHits >= SG::Config::Settings::Get().maxPostYieldHitsBeforeLastStand &&
        state->yieldState != YieldState::LastStand
      ) {
        CleanUp::Animation(target);
        if (SG::Config::Settings::Get().enableLastStand)
          Yield::EnterLastStand(target);
        else {
          Systems::Combat::StopCombat(target);
          Yield::EnterFlee(target);
        }
      }

        switch (state->yieldState) {
          case YieldState::Bleedout:
            state->bleedoutHits++;
            return RE::BSEventNotifyControl::kContinue;

          case YieldState::Flee:
          case YieldState::Cower:
          case YieldState::GetUp:
            Yield::EnterFlee(target);
            return RE::BSEventNotifyControl::kContinue;

          case YieldState::Recover:
            CleanUp::Animation(target);
            Yield::EnterLastStand(target);
            return RE::BSEventNotifyControl::kContinue;
        }

        return RE::BSEventNotifyControl::kContinue;
    }

    // Add a small delay before calculating threshold
    // Useful since sneak attacks sometimes skip this system
    SKSE::GetTaskInterface()->AddTask(
      [handle = target->GetHandle()]() {
        auto actor = handle.get().get();
        if (!actor) return;

        const float currentHealth = actor->AsActorValueOwner()->GetActorValue(RE::ActorValue::kHealth);
        const float maxHealth = actor->GetActorValueMax(RE::ActorValue::kHealth);

        if (maxHealth <= 0.f) return;

        // Initial Entry Point to the FSM game loop (first bleedout state)
        auto cfg = SG::Config::Settings::Get().GetYieldChanceConfig();
        if ((currentHealth / maxHealth) < cfg.healthThreshold) {
          // Block default interaction
          CleanUp::UIElements(actor, true);
          Yield::EnterBleedout(actor);
        }
      });

    return RE::BSEventNotifyControl::kContinue;
  }
}
