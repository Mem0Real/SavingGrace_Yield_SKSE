#pragma once

namespace SG::Systems::Input {
  enum class Modifier {
    None,
    Execute,
    Confiscate
  };

  bool IsExecuteHeld();
  void SetExecuteHeld(bool held);

  Modifier GetModifier();
}
