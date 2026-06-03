#include "pch.h"

#include "Systems/InteractionSystem.h"

#include "Registry/RuntimeCache.h"
#include "Systems/CleanupSystem.h"
#include "Systems/InputSystem.h"
#include "Systems/OutcomeSystem.h"

namespace SG::Systems {
  namespace Interaction {

    bool CanInteract(RE::Actor* actor) {
      if (!actor) return false;

      auto* state = Registry::RuntimeCache::FindActorState(actor);
      if (!state) return false;
      if (state->playerInteracted) return false;

      return state->yieldState == YieldState::Cower;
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

      logger::info("HandleInteraction");

      // Prevent double-interaction
      auto* state = Registry::RuntimeCache::FindActorState(actor);
      if (!state || state->playerInteracted) return;
      state->playerInteracted = true;

      // Block activation immediately
      actor->SetActivationBlocked(true);
      state->yieldState = YieldState::Recover;

      switch (GetIntent()) {
        case Intent::Spare:
          Outcome::Spare(actor);
          break;

        case Intent::Confiscate:
          Outcome::Confiscate(actor);
          break;

        case Intent::Execute:
          Outcome::Execute(actor);
          break;
      }

      Systems::Cleanup::UIElements(actor);
    }
  }
}
