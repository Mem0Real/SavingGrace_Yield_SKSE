#pragma once

#include "Data/YieldType.h"

namespace RE {
  class Actor;
}

namespace SG::Systems::Interaction {
  bool CanInteract(RE::Actor* actor);

  Intent GetIntent();

  const char* GetPrompt();

  void HandleInteraction(RE::Actor* actor);
}
