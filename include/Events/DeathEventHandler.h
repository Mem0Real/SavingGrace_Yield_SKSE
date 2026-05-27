#pragma once

namespace SG::Events {
  class DeathEventHandler : public RE::BSTEventSink<RE::TESDeathEvent> {
    public:
      static DeathEventHandler* GetSingleton();

      RE::BSEventNotifyControl ProcessEvent(
        const RE::TESDeathEvent* event,
        RE::BSTEventSource<RE::TESDeathEvent>*
      ) override;
  };
}
