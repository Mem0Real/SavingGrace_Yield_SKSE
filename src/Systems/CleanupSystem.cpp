#include "pch.h"

#include "Systems/CleanupSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/AliasSystem.h"
#include "Systems/CombatSystem.h"
#include "Systems/InputSystem.h"
#include "Systems/FactionSystem.h"

namespace SG::Systems {
  namespace Cleanup {

    void Animation(RE::Actor* actor) {
      if (!actor) return;

      actor->NotifyAnimationGraph("BleedoutStop");
      actor->NotifyAnimationGraph("IdleForceDefaultState");
    }

    void States(RE::Actor* actor) {
      if (!actor) return;

      Registry::RuntimeCache::ResetState(actor);
    }

    void UIElements(RE::Actor* actor, bool dead) {
      if (!actor) return;

      logger::info("Cleared UI");

      auto* player = RE::PlayerCharacter::GetSingleton();
      if (player) player->UpdateCrosshairs();

      if(dead)
        actor->SetActivationBlocked(false);

      Input::executeHeld = false;
    }

    void Combat(RE::Actor* actor) {
      if (!actor) return;

      Combat::StopCombat(actor);
    }

    void Actor(RE::Actor* actor) {
      if (!actor) return;

      Combat::StopCombat(actor);

      actor->Disable();
    }

    void Clean(RE::Actor* actor, bool dead) {
      if (!actor) return;

      auto* state = Registry::RuntimeCache::FindActorState(actor);
      if (!state) return;

      UIElements(actor, dead);

      state->actorState = dead ? YieldState::None : YieldState::Finished;

      auto* player = RE::PlayerCharacter::GetSingleton();
      if (player) player->UpdateCrosshairs();
    }
  }
}
