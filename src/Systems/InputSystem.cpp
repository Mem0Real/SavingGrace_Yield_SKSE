#include "pch.h"

#include "Systems/InputSystem.h"

namespace SG::Systems::Input {
  Modifier GetModifier() {
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player) return Modifier::None;

    logger::info("[InputSystem] {}", executeHeld);

    if (executeHeld)
      return Modifier::Execute;

    if (player->IsSneaking())
      return Modifier::Confiscate;

    return Modifier::None;
  }
}
