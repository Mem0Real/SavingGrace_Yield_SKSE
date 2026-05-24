#include "pch.h"

#include "Events/HitEventHandler.h"

#include "AI/ActorFilter.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/LastStandSystem.h"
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

    auto* targetState = Registry::RuntimeCache::GetActorState(target);
    if (targetState && Systems::Combat::IsSuppressed(target)) {
      Systems::Combat::StopCombat(target);
      return RE::BSEventNotifyControl::kContinue;
    }

    if (!Systems::Yield::CanYield(target))
      return RE::BSEventNotifyControl::kContinue;

    if (Systems::Yield::IsYielding(target)) {
      auto* state = Registry::RuntimeCache::GetActorState(target);
      if (!state)
        return RE::BSEventNotifyControl::kContinue;

      ++state->postYieldHits;

      if (state->postYieldHits >= 3)
        Systems::LastStand::Enter(target);

      return RE::BSEventNotifyControl::kContinue;
    }

    const auto currentHealth = target->AsActorValueOwner()->GetActorValue(RE::ActorValue::kHealth);
    const auto maxHealth = target->GetActorValueMax(RE::ActorValue::kHealth);

    if (maxHealth < 0.0f)
      return RE::BSEventNotifyControl::kContinue;

    const float healthPercent = currentHealth / maxHealth;

    if (healthPercent < 0.95f) {
      logger::info("{} Start yield", target->GetName());
      Systems::Yield::StartYield(target);
    }

    return RE::BSEventNotifyControl::kContinue;
  }
}
