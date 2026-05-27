#include "pch.h"

#include "Systems/InputSystem.h"

namespace SG::Systems::Input {
  namespace {
    inline bool executeHeld = false;
  }

  bool IsExecuteHeld() {
    return executeHeld;
  }

  void SetExecuteHeld(bool held) {
    executeHeld = held;
  }

  Modifier GetModifier() {
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player) return Modifier::None;

    if (executeHeld)
      return Modifier::Execute;

    if (player->IsSneaking())
      return Modifier::Confiscate;

    return Modifier::None;
  }
}
