#include "pch.h"

#include "Utils/DebugUtils.h"

namespace SG::Debug {

  void Update() {

    if (GetAsyncKeyState(VK_F6) & 1) {

      auto* crosshair = RE::CrosshairPickData::GetSingleton();
      if (!crosshair) return;

      auto ref = crosshair->target[0].get();
      auto* actor = ref ? ref->As<RE::Actor>() : nullptr;

      if (actor) {
        InjectPackage(actor);
      } else {
        RE::SendHUDMessage::ShowHUDMessage("No actor under crosshair");
      }
    }

    if (GetAsyncKeyState(VK_F5) & 1) {

      auto* crosshair = RE::CrosshairPickData::GetSingleton();
      if (!crosshair) return;

      auto ref = crosshair->target[0].get();
      auto* actor = ref ? ref->As<RE::Actor>() : nullptr;

      if (actor) {
        PutPackage(actor);
      } else {
        RE::SendHUDMessage::ShowHUDMessage("No actor under crosshair");
      }
    }

    if (GetAsyncKeyState(VK_F4) & 1) {

      auto* crosshair = RE::CrosshairPickData::GetSingleton();
      if (!crosshair) return;

      auto ref = crosshair->target[0].get();
      auto* actor = ref ? ref->As<RE::Actor>() : nullptr;

      if (actor) {
        HaltCombat(actor);
      } else {
        RE::SendHUDMessage::ShowHUDMessage("No actor under crosshair");
      }
    }
  }

}
