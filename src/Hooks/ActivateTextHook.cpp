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
    if (state->actorState == YieldState::None ||
        state->actorState == YieldState::Finished) {
      return func(a_this, a_target, a_dest);
    }

    // Already interacted — keep blocked until state clears
    if (state->playerInteracted)
      return false;

    // Cower: show our custom prompt
    if (state->actorState == YieldState::Cower) {
      a_dest = Systems::Interaction::GetPrompt();
      return true;
    }

    // All other yield states: block default activation entirely
    return false;
  }

  void ActivateText::Install() {
    stl::write_vfunc <RE::TESNPC, ActivateText>();
  }
}
