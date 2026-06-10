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

  // Holds all factors that determine whether an NPC should yield on a hit.
  struct YieldChanceConfig {
    float healthThreshold{ 0.5f };    // currentHP / maxHP must drop below this
    float levelRatio{ 1.0f };         // targetLevel / aggressorLevel must be <= this (future)
    int32_t allyCount{ 0 };           // nearby allies count required (future)
    float luckFactor{ 0.5f };         // 0.0–1.0 random threshold (future)
  };

  struct Settings {

    // Basic Layer - Simple Options
    bool modEnabled{ true };
    bool enableLastStand{ true };

    YieldChancePreset yieldChancePreset{ YieldChancePreset::Balanced };
    FleeDistancePreset fleeDistancePreset{ FleeDistancePreset::Mid };
    CowerDurationPreset cowerDurationPreset{ CowerDurationPreset::Mid };
    RecoveryDurationPreset recoveryDurationPreset{ RecoveryDurationPreset::Mid };

    // Advanced Layer — Direct values

    // Bleedout
    float bleedoutDuration{ 10.0f / 360.0f };
    float flushCombatDelay{ 3.0f / 360.0f };

    // GetUp
    float getUpDuration{ 3.5f / 360.0f };

    // Flee
    float minFleeDuration{ 8.0f / 360.0f };
    float maxFleeDuration{ 15.0f / 360.0f };
    float advSafeDistance{ 800.0f };
    float advFleeFromDist{ 5000.0f };
    float advFleeToDist{ 10000.0f };

    // Cower
    float advCowerDuration{ 45.0f / 360.0f };
    float cowerDelay{ 1.0f / 360.0f };
    float abandonDistance{ 800.0f };

    // Recover
    float advRecoverDuration{ 120.0f / 360.0f };
    float advRecoverDistance{ 12000.0f };

    // Misc Timers
    float highFiveDelay{ 2.0f / 360.0f };

    // Yield Chance (Advanced)
    float advYieldHealthThreshold{ 0.50f };
    float advYieldLevelRatio{ 1.0f };
    int32_t advYieldAlliesCount{ 0 };
    float advYieldLuckFactor{ 0.5f };
    int32_t yieldMinHitsBeforeBleedout{ 1 };

    // Post-Yield
    int32_t maxPostYieldHitsBeforeLastStand{ 3 };

    // Exclusions
    std::unordered_set<RE::FormID> excludedRaces;
    std::unordered_set<RE::FormID> excludedFactions;
    std::unordered_set<RE::FormID> excludedNPCs;

    bool excludeEssential{ true };
    bool excludeProtected{ true };
    bool excludeSummoned{ true };
    bool excludeChildren{ true };
    bool excludeAnimals{ true };

    // Resets
    void ResetAll();
    void ResetGeneral();
    void ResetBleedout();
    void ResetGetUp();
    void ResetFlee();
    void ResetCower();
    void ResetRecover();
    void ResetMisc();
    void ResetYieldChance();
    void ResetExclusions();

    // Convenience Accessors
    YieldChanceConfig GetYieldChanceConfig() const;

    float GetYieldHealthThreshold() const;
    float GetSafeDistance() const;
    float GetCowerDuration() const;
    float GetRecoverDuration() const;
    float GetRecoverDistance() const;
    float GetMinFleeDuration() const;
    float GetMaxFleeDuration() const;

    std::pair<float, float> GetFleeDistances() const;

    static Settings& Get();
  };

}
