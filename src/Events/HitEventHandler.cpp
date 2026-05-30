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
    if (!event)
      return RE::BSEventNotifyControl::kContinue;

    auto* aggressor = event->cause ? event->cause->As<RE::Actor>() : nullptr;

    if (!aggressor || aggressor != RE::PlayerCharacter::GetSingleton())
      return RE::BSEventNotifyControl::kContinue;

    auto* target = event->target ? event->target->As<RE::Actor>() : nullptr;

    if (AI::IsValidActor(target) == false)
      return RE::BSEventNotifyControl::kContinue;

    if (!Systems::Yield::CanYield(target))
      return RE::BSEventNotifyControl::kContinue;

    // Layer 1: Yielding or Haven't Yield
    // If Yielding check if lastStand, if not last stand, increment...
    // If haven't yielded, check health and add bleedout if less than threshold

    // Already in system
    if (Systems::Yield::HasYielded(target)) {
      auto* state = Registry::RuntimeCache::GetActorState(target);

      if (state->actorState != YieldState::LastStand) {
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
            state->fleeChaseTicks++;

            if (state->fleeChaseTicks >= 2) {
              Systems::Yield::EnterLastStand(target);
              return RE::BSEventNotifyControl::kContinue;
            }

            Systems::Yield::EnterFlee(target);
            return RE::BSEventNotifyControl::kContinue;

          default:
            break;
        }

      } else return RE::BSEventNotifyControl::kContinue;
    }

    const auto currentHealth = target->AsActorValueOwner()->GetActorValue(RE::ActorValue::kHealth);
    const auto maxHealth = target->GetActorValueMax(RE::ActorValue::kHealth);

    if (maxHealth < 0.0f)
      return RE::BSEventNotifyControl::kContinue;

    const float healthPercent = currentHealth / maxHealth;

    if (healthPercent < 0.95f)
      Systems::Yield::EnterBleedout(target);

    return RE::BSEventNotifyControl::kContinue;
  }
}
