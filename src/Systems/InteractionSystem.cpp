#include "pch.h"

#include "Systems/InteractionSystem.h"

#include "Registry/RuntimeCache.h"
#include "Systems/InputSystem.h"
#include "Systems/OutcomeSystem.h"
#include "Systems/YieldSystem.h"

namespace SG::Systems::Interaction {

  bool CanInteract(RE::Actor* actor) {
    if (!actor) return false;

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return false;

    return state->actorState == YieldState::Cower;
  }

  Intent GetIntent() {
    using Systems::Input::Modifier;

    switch (Systems::Input::GetModifier()) {
      case Modifier::Execute: return Intent::Execute;
      case Modifier::Confiscate: return Intent::Confiscate;
      default: return Intent::Spare;
    }
  }

  const char* GetPrompt() {
    switch (GetIntent()) {
      case Intent::Spare: return "Spare";
      case Intent::Confiscate: return "Confiscate";
      case Intent::Execute: return "Execute";
      default: return "";
    }
  }

  void HandleInteraction(RE::Actor* actor) {
    if (!actor) return;

    switch (GetIntent()) {
      case Intent::Spare:
        Systems::Outcome::Spare(actor);
        break;

      case Intent::Confiscate:
        Systems::Outcome::Confiscate(actor);
        break;

      case Intent::Execute:
        Systems::Outcome::Execute(actor);
        break;
    }

    auto* player = RE::PlayerCharacter::GetSingleton();
    if (player) player->UpdateCrosshairs();

    actor->EvaluatePackage(true);
  }
}
