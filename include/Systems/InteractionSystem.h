#pragma once

namespace RE {
  class Actor;
}

namespace SG::Systems::Interaction {
  enum class Intent {
    Spare,
    Confiscate,
    Execute
  };

  bool CanInteract(RE::Actor* actor);

  Intent GetIntent();

  const char* GetPrompt();

  void HandleInteraction(RE::Actor* actor);
}
