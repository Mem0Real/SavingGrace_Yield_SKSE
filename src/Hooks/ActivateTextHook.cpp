#include "pch.h"

#include "Hooks/ActivateTextHook.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/InteractionSystem.h"
#include "Systems/InputSystem.h"

namespace SG::Hooks {
  bool ActivateText::Thunk(
    RE::TESBoundObject* a_this,
    RE::TESObjectREFR* a_target,
    RE::BSString& a_dest
  ) {
    auto* actor = a_target ? a_target->As<RE::Actor>() : nullptr;
    if (!actor) return func(a_this, a_target, a_dest);

    auto* state = Registry::RuntimeCache::FindActorState(actor);
    if (!state) return func(a_this, a_target, a_dest);

    // Only let default activation through when the NPC is fully done
    if (state->yieldState == YieldState::None ||
        state->yieldState == YieldState::Finished) {
      return func(a_this, a_target, a_dest);
    }

    if (state->playerInteracted) return false;

    if (state->yieldState == YieldState::Cower) {
      a_dest = Systems::Interaction::GetPrompt();
      return true;
    }

    auto* player = RE::PlayerCharacter::GetSingleton();
    if (player) player->UpdateCrosshairs();

    return false;
  }

  void ActivateText::Install() {
    stl::write_vfunc <RE::TESNPC, ActivateText>();
  }
}
