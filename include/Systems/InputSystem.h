#pragma once

namespace SG::Systems::Input {
  enum class Modifier {
    None,
    Execute,
    Confiscate
  };

  inline bool executeHeld = false;

  Modifier GetModifier();
}
