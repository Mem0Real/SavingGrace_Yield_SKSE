#pragma once

namespace SG::Events {
  class HitEventHandler : public RE::BSTEventSink<RE::TESHitEvent> {
    public:
      static HitEventHandler* GetSingleton();

      RE::BSEventNotifyControl ProcessEvent(
        const RE::TESHitEvent* event,
        RE::BSTEventSource<RE::TESHitEvent>* srouce
      ) override;
  };
}
