#pragma once

#include <cstdint>
#include <string>
#include <unordered_set>
#include <utility>

#include "Config/Presets.h"

namespace RE {
  class BGSKeyword;
  class TESFaction;
}

namespace SG::Config {

  struct YieldChanceConfig {
    float healthThreshold { 0.5f };
    float levelRatio { 1.0f };
    int32_t allyCount { 0 };
    float luckFactor { 0.5f };
  };

  struct Settings {
    bool modEnabled{ true };
    bool enableLastStand{ true };

    YieldChancePreset yieldChancePreset { YieldChancePreset::Balanced };
    YieldDurationPreset yieldDurationPreset { YieldDurationPreset::Medium };

    float bleedoutDuration { 10.0f / 360.0f };
    float minFleeDuration { 8.0f / 360.0f };
    float maxFleeDuration { 15.0f / 360.0f };
    float cowerDuration { 45.0f / 360.0f };
    float recoverDuration { 45.0f / 360.0f };

    float fleeDistance { 10000.0f };
    float recoverDistance { 12000.0f };

    // Yield Chance advanced (controlled by yieldChancePreset)
    float healthThreshold { 0.50f };
    float levelRatio { 1.0f };
    int32_t allyCount { 0 };
    float luckFactor { 0.5f };

    // Manual entries
    float getUpDuration { 3.5f / 360.0f };
    float highFiveDelay { 2.0f / 360.0f };
    float safeDistance { 800.0f };         // min distance from player to enter cower
    float abandonDistance { 800.0f };      // max distance before cower completes

    // Hidden / advanced system entries
    float cowerDelay { 1.0f / 360.0f };
    float flushCombatDelay { 3.0f / 360.0f };

    int32_t maxPostYieldHitsBeforeLastStand { 3 };
    int32_t minHitsBeforeBleedout { 1 };

    std::unordered_set<RE::FormID> excludedRaces;
    std::unordered_set<RE::FormID> excludedFactions;
    std::unordered_set<RE::FormID> excludedNPCs;

    bool excludeEssential { true };
    bool excludeProtected { true };
    bool excludeSummoned { true };
    bool excludeChildren { true };
    bool excludeAnimals { true };

    void ResetAll();
    void ResetGeneral();
    void ResetTimers();
    void ResetFlee();
    void ResetCower();
    void ResetRecover();
    void ResetYieldChance();
    void ResetMisc();
    void ResetExclusions();

    YieldChanceConfig GetYieldChanceConfig() const;
    void ApplyYieldChancePresetValues();
    void ApplyYieldDurationPresetValues();

    float GetBleedoutDuration() const;
    float GetMinFleeDuration() const;
    float GetMaxFleeDuration() const;
    float GetCowerDuration() const;
    float GetRecoverDuration() const;
    float GetFleeDistance() const;
    float GetRecoverDistance() const;

    static Settings& Get();
  };
}
