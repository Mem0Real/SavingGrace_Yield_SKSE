#include "pch.h"

#include "Systems/InputSystem.h"

namespace {
  bool executeHeld = false;
}

namespace SG::Systems::Input {
  void ProcessModifierEvent(RE::ButtonEvent* button) {
    const auto key = button->GetIDCode();

    // Left shift (42) or Right shift (54)
    if (key != 42 && key != 54)
      return;

    const bool pressed = button->IsPressed();

    if (executeHeld == pressed)
      return;

    executeHeld = pressed;

    auto* player = RE::PlayerCharacter::GetSingleton();
    if (player) player->UpdateCrosshairs();
  }

  void ResetModifierState() {
    if (!executeHeld) return;
    executeHeld = false;
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (player) player->UpdateCrosshairs();
  }

  Modifier GetModifier() {
    if (executeHeld)
      return Modifier::Execute;

    auto* player = RE::PlayerCharacter::GetSingleton();

    if (player && player->IsSneaking())
      return Modifier::Confiscate;

    return Modifier::None;
  }
}
