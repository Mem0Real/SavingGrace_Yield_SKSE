#include "pch.h"

#include "Events/HitEventHandler.h"

#include "AI/ActorFilter.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/CleanupSystem.h"
#include "Systems/YieldSystem.h"

namespace SG::Events {
  HitEventHandler* HitEventHandler::GetSingleton() {
    static HitEventHandler singleton;
    return std::addressof(singleton);
  }

  RE::BSEventNotifyControl HitEventHandler::ProcessEvent(
    const RE::TESHitEvent* event,
    RE::BSTEventSource<RE::TESHitEvent>*
  ) {

    if (!event) return RE::BSEventNotifyControl::kContinue;

    auto* aggressor =  event->cause ? event->cause->As<RE::Actor>() :  nullptr;
    if (!aggressor) return RE::BSEventNotifyControl::kContinue;

    // If aggressor isn't the pc or companion, skiddadle outta here
    if (!(AI::IsPlayerOrFollower(aggressor)))
      return RE::BSEventNotifyControl::kContinue;

    // Run multiple checks to validate npc in qn
    RE::Actor* target = event->target ? event->target->As<RE::Actor>() : nullptr;
    if (target->IsInBleedout())
      logger::info("{} bleeding out.", target->GetName());

    if (!target || !AI::IsValidActor(target))
      return RE::BSEventNotifyControl::kContinue;

    // If NPC already in system
    if (Registry::RuntimeCache::HasActorState(target)) {

      // Runtime cache is the main source of truth
      // Most data is stored and tracked from this registry
      auto* state = Registry::RuntimeCache::FindActorState(target);

      if (state && state->actorState != YieldState::LastStand) {
        ++state->postYieldHits;

        // Enter Last Stand
        if (state->postYieldHits >= 3) {
          Systems::Cleanup::Animation(target);
          Systems::Yield::EnterLastStand(target);
          return RE::BSEventNotifyControl::kContinue;
        }

        // Re-initiate flee
        switch (state->actorState) {
          case YieldState::Flee:
          case YieldState::Cower:
          case YieldState::Recover:

            Registry::RuntimeCache::ResetState(target);

            state->fleeChaseTicks++;  // Different from postYieldHits since this specifically targets post bleedout

            if (state->fleeChaseTicks >= 2) {
              Systems::Yield::EnterLastStand(target);
              return RE::BSEventNotifyControl::kContinue;
            }

            // Entry point to the FSM game logic
            Systems::Yield::EnterFlee(target);

            return RE::BSEventNotifyControl::kContinue;

          default:
            break;
        }
      } else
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
        if ((currentHealth / maxHealth) < 0.95f)
          Systems::Yield::EnterBleedout(actor);
      });

    return RE::BSEventNotifyControl::kContinue;
  }
}
