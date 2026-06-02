#include "pch.h"

#include "Events/AnimationEventHandler.h"
#include "Registry/RuntimeCache.h"
#include "Systems/YieldSystem.h"


namespace SG::Events {
  AnimationEventHandler* AnimationEventHandler::GetSingleton() {
    static AnimationEventHandler singleton;
    return std::addressof(singleton);
  }

  RE::BSEventNotifyControl AnimationEventHandler::ProcessEvent(
    const RE::BSAnimationGraphEvent* event,
    RE::BSTEventSource<RE::BSAnimationGraphEvent>*
  ) {

    if (!event || !event->holder)
      return RE::BSEventNotifyControl::kContinue;

    auto* actor = event->holder->As<RE::Actor>();
    if (!actor)
      return RE::BSEventNotifyControl::kContinue;

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state)
      return RE::BSEventNotifyControl::kContinue;

    // Bleedout completed -> transition to Cower
    if (state->actorState == YieldState::Bleedout &&
      event->tag == "BleedoutStop"
    ) {
      Systems::Yield::EnterCower(actor);
      return RE::BSEventNotifyControl::kContinue;
    }

    return RE::BSEventNotifyControl::kContinue;
  }
}
