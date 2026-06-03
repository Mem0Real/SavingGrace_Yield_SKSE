#pragma once

#include "RE/Skyrim.h"

namespace SG::Shared {
  inline RE::Actor* g_targetActor = nullptr;
  inline RE::TESPackage* g_createdPackage = nullptr;
}

namespace SG::YieldData {
  inline constexpr float k_BleedoutDuration = 6.f  / 360.f;
  inline constexpr float k_GettingUpDuration = 5.f  / 360.f;
  inline constexpr float k_FleeDuration = 15.f  / 360.f;
  inline constexpr float k_CowerTimeout = 30.f  / 360.f;
  inline constexpr float k_FlushCombatDelay = 3.0f  / 360.f;
  inline constexpr float k_HighFiveDelay = 2.0f  / 360.f;
  inline constexpr float k_TeleportDelay = 3.0f  / 360.f;
  inline constexpr float k_RecoverDuration = 120.0f / 360.f;

  void BuildFleePackage(RE::Actor* actor, RE::Actor* from);
}
