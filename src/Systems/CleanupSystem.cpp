#include "pch.h"

#include "Systems/CleanUpSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/InputSystem.h"

namespace SG::Systems::CleanUp {
  void Actor(RE::Actor* actor) {
    if (!actor) return;

    // Combat::StopCombat(actor);
    // Registry::RuntimeCache::RemoveActorState(actor);
    // actor->Disable();
    actor->SetActivationBlocked(false);

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (state) state->yieldState = YieldState::Finished;
  }

   void Animation(RE::Actor* actor) {
    if (!actor) return;

    actor->NotifyAnimationGraph("BleedoutStop");
    // actor->NotifyAnimationGraph("IdleCowering");
    actor->NotifyAnimationGraph("IdleDefaultActorState");
  }

  void Flags(RE::Actor* actor) {
    auto& flags = actor->GetActorRuntimeData().boolFlags;
    flags.reset(RE::Actor::BOOL_FLAGS::kNoBleedoutRecovery);
    flags.reset(RE::Actor::BOOL_FLAGS::kInBleedoutAnimation);
    flags.reset(RE::Actor::BOOL_FLAGS::kMovementBlocked);
    flags.reset(RE::Actor::BOOL_FLAGS::kAttackingDisabled);
    flags.reset(RE::Actor::BOOL_FLAGS::kCastingDisabled);
  }

  void UIElements(RE::Actor* actor, bool blocked) {
    if (!actor) return;

    actor->SetActivationBlocked(blocked);

    auto* player = RE::PlayerCharacter::GetSingleton();
    if (player) player->UpdateCrosshairs();
  }
}
