#pragma once

namespace SG::Events {
  class InputEventHandler : public RE::BSTEventSink<RE::InputEvent*> {
    public:
      static InputEventHandler* GetSingleton();

      RE::BSEventNotifyControl ProcessEvent(
        RE::InputEvent* const* a_event,
        RE::BSTEventSource<RE::InputEvent*>*
      ) override;
  };
}
