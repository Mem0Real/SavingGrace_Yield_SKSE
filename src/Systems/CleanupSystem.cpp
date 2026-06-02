#include "pch.h"

#include "Systems/CleanupSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/InputSystem.h"

namespace SG::Systems {
  namespace Cleanup {
    void Animation(RE::Actor* actor) {
      if (!actor) return;

      actor->NotifyAnimationGraph("BleedoutStop");
      actor->NotifyAnimationGraph("IdleDefaultActorState");
    }

    void UIElements(RE::Actor* actor) {
      if (!actor) return;

      auto* player = RE::PlayerCharacter::GetSingleton();
      if (player) player->UpdateCrosshairs();

      Input::executeHeld = false;

      // NOTE: SetActivationBlocked is NOT called here.
      // The yield state machine controls activation blocking.
    }

    void Actor(RE::Actor* actor) {
      if (!actor) return;

      Combat::StopCombat(actor);
      actor->Disable();
    }

    void Clean(RE::Actor* actor, [[maybe_unused]] bool dead) {
      if (!actor) return;

      auto* state = Registry::RuntimeCache::FindActorState(actor);
      if (!state) return;

      auto& flags = actor->GetActorRuntimeData().boolFlags;
      flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
      flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
      flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
      flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
      flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);

      actor->NotifyAnimationGraph("BleedoutStop");
      actor->SetActivationBlocked(false);          // Only unblock here
      state->actorState = YieldState::Finished;

      actor->EvaluatePackage(true, true);

      auto* player = RE::PlayerCharacter::GetSingleton();
      if (player) player->UpdateCrosshairs();

      Input::executeHeld = false;
    }
  }
}
