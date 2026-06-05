#include "pch.h"

#include "Events/InputEventHandler.h"

#include "Registry/RuntimeCache.h"
#include "Systems/InputSystem.h"
#include "Systems/InteractionSystem.h"
#include "Systems/InputSystem.h"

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
    if (!actor) return RE::BSEventNotifyControl::kContinue;

    // If npc isn't in valid state to be intracted, exit to vanilla
    if (!Systems::Interaction::CanInteract(actor))
      return RE::BSEventNotifyControl::kContinue;

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state ||
      state->yieldState == YieldState::None ||
      state->yieldState == YieldState::LastStand
    )
      return RE::BSEventNotifyControl::kContinue;

    for (auto* event = *a_event; event; event = event->next) {
      auto* button = event->AsButtonEvent();
      if (!button) continue;

      const auto key = button->GetIDCode();

      // Shift
      if (key == 42 || key == 54) {
        bool pressed = button->IsPressed();

        if (Systems::Input::executeHeld != pressed) {
          Systems::Input::executeHeld = pressed;
        }

        auto* player = RE::PlayerCharacter::GetSingleton();
        if (player) player->UpdateCrosshairs();
      }

      // Activate
      if (key == 18 && button->IsDown()) {
        auto ui = RE::UI::GetSingleton();

        // Disable activation key if menu open
        if (ui) {
          bool isPaused = ui->GameIsPaused();
          bool isMenuOpen =
            ui->IsApplicationMenuOpen() ||
            ui->IsItemMenuOpen() ||
            ui->IsModalMenuOpen();

          if (isPaused || isMenuOpen)
            return RE::BSEventNotifyControl::kContinue;
        }

        Systems::Interaction::HandleInteraction(actor);

        auto* player = RE::PlayerCharacter::GetSingleton();
        if(player) player->UpdateCrosshairs();
      }
    }
    return RE::BSEventNotifyControl::kStop;
    // return RE::BSEventNotifyControl::kContinue;
  }
}
