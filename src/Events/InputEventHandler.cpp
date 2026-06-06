#include "pch.h"

#include "Events/InputEventHandler.h"

#include "Registry/RuntimeCache.h"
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

    // Resolve crosshair target
    auto* crosshair = RE::CrosshairPickData::GetSingleton();
    RE::Actor* actor = nullptr;
    bool validTarget = false;

    if (crosshair){
      auto ref = crosshair->target[0].get();
      actor = ref ? ref->As<RE::Actor>() : nullptr;

      if (actor && Systems::Interaction::CanInteract(actor)) {
        auto* state = Registry::RuntimeCache::FindActorState(actor);
        validTarget = state &&
          state->yieldState != YieldState::None &&
          state->yieldState != YieldState::LastStand;
      }
    }

    for (auto* event = *a_event; event; event = event->next) {
      auto* button = event->AsButtonEvent();
      if (!button) continue;

      const auto key = button->GetIDCode();

      // Shift
      if (key == 42 || key == 54) {
        Systems::Input::ProcessModifierEvent(button);
        continue;
      }

      // Activate (E)
      if (validTarget && key == 18 && button->IsDown()) {
        auto ui = RE::UI::GetSingleton();

        // Disable process activation while menu is open
        if (ui) {
          const bool blocked =
            ui->GameIsPaused() ||
            ui->IsApplicationMenuOpen() ||
            ui->IsItemMenuOpen() ||
            ui->IsModalMenuOpen();

          if (blocked)
            return RE::BSEventNotifyControl::kContinue;
        }

        Systems::Interaction::HandleInteraction(actor);

        auto* player = RE::PlayerCharacter::GetSingleton();
        if(player) player->UpdateCrosshairs();
      }
    }

    return RE::BSEventNotifyControl::kContinue;
  }
}
