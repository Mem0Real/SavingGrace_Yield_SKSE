#include "pch.h"
#include "Config/Settings.h"

namespace SG::Config {
  float Settings::GetYieldHealthThreshold() const {
    return GetYieldChanceConfig().healthThreshold;
  }

  YieldChanceConfig Settings::GetYieldChanceConfig() const {
    switch (yieldChancePreset) {
      case YieldChancePreset::Cowardly:
        return { 0.8f, 0.5f, 0, 0.3f };

      case YieldChancePreset::Balanced:
        return { 0.5f, 1.0f, 1, 0.5f };

      case YieldChancePreset::Brave:
        return { 0.15f, 2.0f, 3, 0.8f };

      case YieldChancePreset::Realistic:
        return { 0.35f, 1.0f, 1, 0.4f };

      case YieldChancePreset::Custom:
        return { advYieldHealthThreshold, advYieldLevelRatio, advYieldAlliesCount, advYieldLuckFactor };
    }
    return { advYieldHealthThreshold, advYieldLevelRatio, advYieldAlliesCount, advYieldLuckFactor };
  }

  float Settings::GetSafeDistance() const {
    switch (fleeDistancePreset) {
      case FleeDistancePreset::None:
        return 0.0f;

      case FleeDistancePreset::Short:
        return 400.0f;

      case FleeDistancePreset::Mid:
        return 800.0f;

      case FleeDistancePreset::Far:
        return 1600.0f;

      case FleeDistancePreset::Custom:
        return advSafeDistance;

    }
    return advSafeDistance;
  }

  float Settings::GetCowerDuration() const {
    switch (cowerDurationPreset) {
      case CowerDurationPreset::Short:
        return 15.0f / 360.0f;

      case CowerDurationPreset::Mid:
        return 45.0f / 360.0f;

      case CowerDurationPreset::Long:
        return 90.0f / 360.0f;

      case CowerDurationPreset::Custom:
        return advCowerDuration;

    }
    return advCowerDuration;
  }

  float Settings::GetRecoverDuration() const {
    switch (recoveryDurationPreset) {
      case RecoveryDurationPreset::Short:
        return 30.0f / 360.0f;

      case RecoveryDurationPreset::Mid:
        return 120.0f / 360.0f;

      case RecoveryDurationPreset::Long:
        return 300.0f / 360.0f;

      case RecoveryDurationPreset::Custom:
        return advRecoverDuration;

    }
    return advRecoverDuration;
  }

  float Settings::GetMinFleeDuration() const {
    switch (fleeDistancePreset) {
      case FleeDistancePreset::None:
        return 0.0f;

      case FleeDistancePreset::Short:
        return 5.0f / 360.0f;

      case FleeDistancePreset::Mid:
        return 8.0f / 360.0f;

      case FleeDistancePreset::Far:
        return 15.0f / 360.0f;

      case FleeDistancePreset::Custom:
        return minFleeDuration;
    }
    return minFleeDuration;
  }

  float Settings::GetMaxFleeDuration() const {
    switch (fleeDistancePreset) {
      case FleeDistancePreset::None:
        return 0.0f;

      case FleeDistancePreset::Short:
        return 10.0f / 360.0f;

      case FleeDistancePreset::Mid:
        return 15.0f / 360.0f;

      case FleeDistancePreset::Far:
        return 30.0f / 360.0f;

      case FleeDistancePreset::Custom:
        return maxFleeDuration;
    }
    return maxFleeDuration;
  }

  float Settings::GetRecoverDistance() const {
    switch (recoveryDurationPreset) {
      case RecoveryDurationPreset::Short:
        return 6000.0f;

      case RecoveryDurationPreset::Mid:
        return 12000.0f;

      case RecoveryDurationPreset::Long:
        return 24000.0f;

      case RecoveryDurationPreset::Custom:
        return advRecoverDistance;
    }
    return advRecoverDistance;
  }

  std::pair<float, float> Settings::GetFleeDistances() const {
    switch (fleeDistancePreset) {
      case FleeDistancePreset::None:
        return { 0.0f, 0.0f };

      case FleeDistancePreset::Short:
        return { 2000.0f, 5000.0f };

      case FleeDistancePreset::Mid:
        return { 5000.0f, 10000.0f };

      case FleeDistancePreset::Far:
        return { 8000.0f, 20000.0f };

      case FleeDistancePreset::Custom:
        return { advFleeFromDist, advFleeToDist };
    }
    return { advFleeFromDist, advFleeToDist };
  }

  void Settings::ResetAll() {
    *this = Settings{};
  }

  void Settings::ResetGeneral() {
    Settings def;
    modEnabled = def.modEnabled;
    enableLastStand = def.enableLastStand;
    maxPostYieldHitsBeforeLastStand = def.maxPostYieldHitsBeforeLastStand;
  }

  void Settings::ResetBleedout() {
    Settings def;
    bleedoutDuration = def.bleedoutDuration;
    flushCombatDelay = def.flushCombatDelay;
  }

  void Settings::ResetGetUp() {
    Settings def;
    getUpDuration = def.getUpDuration;
  }

  void Settings::ResetFlee() {
    Settings def;
    fleeDistancePreset = def.fleeDistancePreset;
    minFleeDuration = def.minFleeDuration;
    maxFleeDuration = def.maxFleeDuration;
    advSafeDistance = def.advSafeDistance;
    advFleeFromDist = def.advFleeFromDist;
    advFleeToDist = def.advFleeToDist;
  }

  void Settings::ResetCower() {
    Settings def;
    cowerDurationPreset = def.cowerDurationPreset;
    advCowerDuration = def.advCowerDuration;
    cowerDelay = def.cowerDelay;
    abandonDistance = def.abandonDistance;
  }

  void Settings::ResetRecover() {
    Settings def;
    recoveryDurationPreset = def.recoveryDurationPreset;
    advRecoverDuration = def.advRecoverDuration;
    advRecoverDistance = def.advRecoverDistance;
  }

  void Settings::ResetMisc() {
    Settings def;
    highFiveDelay = def.highFiveDelay;
  }

  void Settings::ResetYieldChance() {
    Settings def;
    yieldChancePreset = def.yieldChancePreset;
    advYieldHealthThreshold = def.advYieldHealthThreshold;
    advYieldLevelRatio = def.advYieldLevelRatio;
    advYieldAlliesCount = def.advYieldAlliesCount;
    advYieldLuckFactor = def.advYieldLuckFactor;
    yieldMinHitsBeforeBleedout = def.yieldMinHitsBeforeBleedout;
  }

  void Settings::ResetExclusions() {
    Settings def;
    excludeEssential = def.excludeEssential;
    excludeProtected = def.excludeProtected;
    excludeSummoned = def.excludeSummoned;
    excludeChildren = def.excludeChildren;
    excludeAnimals = def.excludeAnimals;
    excludedRaces = def.excludedRaces;
    excludedFactions = def.excludedFactions;
    excludedNPCs = def.excludedNPCs;
  }

  Settings& Settings::Get() {
    static Settings instance;
    return instance;
  }
}
