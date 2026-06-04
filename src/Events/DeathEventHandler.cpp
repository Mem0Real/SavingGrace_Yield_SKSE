#include "pch.h"

#include "Events/DeathEventHandler.h"

#include "Registry/RuntimeCache.h"
#include "Systems/CleanupSystem.h"

namespace SG::Events {
  DeathEventHandler* DeathEventHandler::GetSingleton() {
    static DeathEventHandler singleton;
    return std::addressof(singleton);
  }

  RE::BSEventNotifyControl DeathEventHandler::ProcessEvent(
    const RE::TESDeathEvent* event,
    RE::BSTEventSource<RE::TESDeathEvent>*
  ) {
    if (!event || !event->actorDying || !event->actorKiller)
      return RE::BSEventNotifyControl::kContinue;

    auto* actor = event->actorDying->As<RE::Actor>();
    if (!actor) return RE::BSEventNotifyControl::kContinue;

    auto* killer = event->actorKiller->As<RE::Actor>();
    if(!killer || killer != RE::PlayerCharacter::GetSingleton())
      return RE::BSEventNotifyControl::kContinue;

    bool yielded = Registry::RuntimeCache::HasActorState(actor);
    if (!yielded) return RE::BSEventNotifyControl::kContinue;

    logger::info("{} died. Cleaning yield data.", actor->GetName());

    Systems::Cleanup::UIElements(actor);
    Systems::Cleanup::Actor(actor); //(Actor*, dead)

    return RE::BSEventNotifyControl::kContinue;
  }
}
