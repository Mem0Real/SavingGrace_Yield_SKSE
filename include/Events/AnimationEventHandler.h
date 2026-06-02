#pragma once

namespace SG::Events {
  class AnimationEventHandler : public RE::BSTEventSink<RE::BSAnimationGraphEvent> {
    public:
      static AnimationEventHandler* GetSingleton();

      RE::BSEventNotifyControl ProcessEvent(
        const RE::BSAnimationGraphEvent* event,
        RE::BSTEventSource<RE::BSAnimationGraphEvent>*
      ) override;

    private:
      AnimationEventHandler() = default;
      AnimationEventHandler(const AnimationEventHandler&) = delete;
      AnimationEventHandler& operator=(const AnimationEventHandler&) = delete;
  };
}
