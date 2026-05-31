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

      // if (state->playerInteracted) return false;

      return state->actorState == YieldState::Cower;

      // switch (state->actorState) {
      //   case YieldState::Cower:
      //     return true;

      //   case YieldState::Flee:
      //     return false;

      //   default:
      //     return false;
      // }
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

      auto* state = Registry::RuntimeCache::FindActorState(actor);
      if(state) state->playerInteracted = true;

      Systems::Cleanup::Combat(actor);
      Systems::Cleanup::UI(actor);
    }
  }
}
