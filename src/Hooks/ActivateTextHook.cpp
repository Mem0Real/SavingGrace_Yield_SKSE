#include "pch.h"

#include "Hooks/ActivateTextHook.h"

#include "Registry/RuntimeCache.h"
#include "Systems/InteractionSystem.h"

#include "Util/Util.h"

namespace Hooks {

  bool ActivateTextHook::Thunk(RE::TESBoundObject*,
    RE::TESObjectREFR* a_target,
    RE::BSString& a_dest
  ) {

    auto* actor = a_target ? a_target ->As<RE::Actor>() : nullptr;

    if (!actor) return func(nullptr, a_target, a_dest);

    auto* state = SG::Registry::RuntimeCache::GetActorState(actor);

    if (!state) return func(nullptr, a_target, a_dest);

    switch (state->actorState) {

      case SG::YieldState::Bleedout:
      case SG::YieldState ::Flee:
        return false;

      case SG::YieldState::Cower:
        a_dest = SG::Systems::Interaction::GetPrompt();
        return true;

      default:
        break;
    }

    return func(nullptr, a_target, a_dest);
  }

  void ActivateTextHook::Install() {

    stl::write_vfunc <RE::TESNPC, ActivateTextHook>();

    logger::info("ActivateTextHook installed");
  }
}
