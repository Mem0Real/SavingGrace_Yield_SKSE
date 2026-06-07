#pragma once

#include "RE/Skyrim.h"

namespace SG::Shared {
  inline RE::Actor* g_targetActor = nullptr;
  inline RE::TESPackage* g_createdPackage = nullptr;
}

namespace SG::YieldData {
  // Bleedout
  inline constexpr float k_bleedoutDuration = 10.f / 360.f;

  // GetUp
  inline constexpr float k_getUpDuration = 3.5f / 360.f;

  // Flee
  inline constexpr float k_minFleeDuration = 8.f / 360.f;
  inline constexpr float k_maxFleeDuration = 15.f / 360.f;
  inline constexpr uint16_t k_safeDistance = 800;

  // Cower
  inline constexpr float k_cowerDuration = 45.f / 360.f;
  inline constexpr uint16_t k_abandonDistance = 800;

  // Recover
  inline constexpr float k_recoverDuration = 100.f / 360.f;
  inline constexpr uint16_t k_recoverDistance = 12000;

  // Misc
  inline constexpr float k_cowerDelay = 1.0f / 360.f;
  inline constexpr float k_flushCombatDelay = 3.0f / 360.f;
  inline constexpr float k_highFiveDelay = 2.0f / 360.f;
}
