#pragma once

namespace RE {
  class ButtonEvent;
}

namespace SG::Systems::Input {
  enum class Modifier {
    None,
    Execute,
    Confiscate
  };

  void ProcessModifierEvent(RE::ButtonEvent* button);

  void ResetModifierState();

  Modifier GetModifier();
}
