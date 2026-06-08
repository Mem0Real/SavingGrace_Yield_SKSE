#include "pch.h"

#include "Systems/InteractionSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CleanUpSystem.h"
#include "Systems/InputSystem.h"
#include "Systems/OutcomeSystem.h"
#include "Utils/GameTime.h"


namespace SG::Systems::Interaction {
  bool CanInteract(RE::Actor* actor) {
    if (!actor) return false;

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state || state->playerInteracted)
      return false;

    return true;
  }

  Intent GetIntent() {
    switch (Input::GetModifier()) {

      case Input::Modifier::Execute:
      return Intent::Execute;

      case Input::Modifier::Confiscate:
      return Intent::Confiscate;

      default:
      return Intent::Spare;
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

    // Prevent double-interaction
    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state || state->playerInteracted) return;

    switch (GetIntent()) {
      case Intent::Confiscate:
        Outcome::Confiscate(actor);
        break;

      case Intent::Execute:
        Outcome::Execute(actor);
        break;

      case Intent::Spare:
        Outcome::Spare(actor);
        break;
    }

    state->playerInteracted = true;

    // CleanUp::UIElements(actor);
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (player) player->UpdateCrosshairs();
  }
}
