#include "pch.h"

#include "Hooks/ActivateTextHook.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/InteractionSystem.h"
#include "Systems/InputSystem.h"
#include "Util/Util.h"

namespace SG::Hooks {
  bool ActivateTextHook::Thunk(
    RE::TESBoundObject*,
    RE::TESObjectREFR* a_target,
    RE::BSString& a_dest
  ) {
    auto* actor = a_target ? a_target->As<RE::Actor>() : nullptr;
    if (!actor) return func(nullptr, a_target, a_dest);

    bool yielded = Registry::RuntimeCache::HasActorState(actor);
    if (!yielded) return func(nullptr, a_target, a_dest);

    auto* state = Registry::RuntimeCache::GetActorState(actor);
    if (!state) return func(nullptr, a_target, a_dest);

    if (state->playerInteracted)
      return func(nullptr, a_target, a_dest);

    // Vanilla text for recover only, custom for cower, none for the rest
    switch (state->actorState) {
      case YieldState::Bleedout:
      case YieldState::Flee:
        return false;

      case YieldState::Cower:
        a_dest = Systems::Interaction::GetPrompt();
        return true;

      default:
        break;
    }

    auto* player = RE::PlayerCharacter::GetSingleton();
    if (player) player->UpdateCrosshairs();

    return func(nullptr, a_target, a_dest);
  }

  void ActivateTextHook::Install() {
    stl::write_vfunc <RE::TESNPC, ActivateTextHook>();
  }
}
