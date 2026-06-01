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

    void UI(RE::Actor* actor) {
      if (!actor) return;

      auto* player = RE::PlayerCharacter::GetSingleton();
      if (player) player->UpdateCrosshairs();

      actor->SetActivationBlocked(false);

      Input::executeHeld = false;
    }

    void Combat(RE::Actor* actor) {
      if (!actor) return;

      Combat::StopCombat(actor);
    }

    void Actor(RE::Actor* actor) {
      if (!actor) return;

      Alias::Release(actor);
      Combat::StopCombat(actor);
      Faction::Unset(actor, true);

      actor->Disable();
    }

    void Clean(RE::Actor* actor, bool dead) {
      if (!actor) return;

      auto* state = Registry::RuntimeCache::FindActorState(actor);
      if (!state) return;

      Alias::Release(actor);
      Faction::Unset(actor, dead);

      Input::executeHeld = false;

      state->actorState = YieldState::Finished;

      UI(actor);

      auto* player = RE::PlayerCharacter::GetSingleton();
      if (player) player->UpdateCrosshairs();
    }
  }
}
