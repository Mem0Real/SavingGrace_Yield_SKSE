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

    if (!Systems::Interaction::CanInteract(actor))
      return func(a_this, a_target, a_dest);

    // NPC is in system & not interacted with yet -> show custom UI.
    a_dest = Systems::Interaction::GetPrompt();

    auto* player = RE::PlayerCharacter::GetSingleton();
    if (player) player->UpdateCrosshairs();

    return true;
  }

  void ActivateText::Install() {
    stl::write_vfunc <RE::TESNPC, ActivateText>();
  }
}
