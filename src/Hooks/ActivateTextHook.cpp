#include "pch.h"

#include "Hooks/ActivateTextHook.h"

#include "Systems/InteractionSystem.h"

namespace SG::Hooks {
  bool __fastcall ActivateText::Thunk(
    RE::TESBoundObject* a_this,
    RE::TESObjectREFR* a_target,
    RE::BSString& a_dest
  ) {
    if (!a_target)
      return func(a_this, a_target, a_dest);

    auto* actor = a_target->As<RE::Actor>();
    if (!actor)
      return func(a_this, a_target, a_dest);

    if (!Systems::Interaction::CanInteract(actor))
      return func(a_this, a_target, a_dest);

    // NPC is in system & not interacted with yet -> show custom UI.
    a_dest = Systems::Interaction::GetPrompt();

    return true;
  }

  void ActivateText::Install() {
    stl::write_vfunc <RE::TESNPC, ActivateText>();
  }
}
