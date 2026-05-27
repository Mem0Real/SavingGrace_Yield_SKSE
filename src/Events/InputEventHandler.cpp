#include "pch.h"

#include "Events/InputEventHandler.h"

#include "Systems/InputSystem.h"
#include "Systems/InteractionSystem.h"

namespace SG::Events {

  InputEventHandler* InputEventHandler::GetSingleton() {
    static InputEventHandler singleton;
    return std::addressof(singleton);
  }

  RE::BSEventNotifyControl InputEventHandler::ProcessEvent(
    RE::InputEvent* const* a_event,
    RE::BSTEventSource<RE::InputEvent*>*
  ) {
    if (!a_event)
      return RE::BSEventNotifyControl::kContinue;

    auto* crosshair = RE::CrosshairPickData::GetSingleton();
    if (!crosshair)
      return RE::BSEventNotifyControl::kContinue;

    auto ref = crosshair->target[0].get();
    auto* actor = ref ? ref->As<RE::Actor>() : nullptr;

    if (!SG::Systems::Interaction::CanInteract(actor))
      return RE::BSEventNotifyControl::kContinue;

    for (auto* event = *a_event; event; event = event->next) {
      auto* button = event->AsButtonEvent();
      if (!button) continue;

      const auto key = button->GetIDCode();

      // Shift
      if (key == 42 || key == 54) {
        Systems::Input::SetExecuteHeld(button->IsPressed());

        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) return RE::BSEventNotifyControl::kContinue;

        player->UpdateCrosshairs();
      }

      // Activate
      if (key == 18) {
        Systems::Interaction::HandleInteraction(actor);
        return RE::BSEventNotifyControl::kContinue;
      }
    }

    return RE::BSEventNotifyControl::kContinue;
  }
}
