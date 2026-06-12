#include "pch.h"
#include "Config/Settings.h"

namespace SG::Config {

  YieldChanceConfig Settings::GetYieldChanceConfig() const {
    switch (yieldChancePreset) {
      case YieldChancePreset::Cowardly:
        return { 0.8f, 0.5f, 0, 0.3f };

      case YieldChancePreset::Balanced:
        return { 0.5f, 1.0f, 1, 0.5f };

      case YieldChancePreset::Brave:
        return { 0.15f, 2.0f, 3, 0.8f };

      case YieldChancePreset::Custom:
        return { healthThreshold, levelRatio, allyCount, luckFactor };
    }

    return { healthThreshold, levelRatio, allyCount, luckFactor };
  }

  void Settings::ApplyYieldChancePresetValues() {
    if (yieldChancePreset == YieldChancePreset::Custom)
      return;

    auto cfg = GetYieldChanceConfig();
    healthThreshold = cfg.healthThreshold;
    levelRatio = cfg.levelRatio;
    allyCount = cfg.allyCount;
    luckFactor = cfg.luckFactor;
  }


  // Timer accessors (driven by yieldDurationPreset)
  float Settings::GetBleedoutDuration() const {
    switch (yieldDurationPreset) {
      case YieldDurationPreset::Short:
        return  5.0f / 360.0f;

      case YieldDurationPreset::Medium:
        return 10.0f / 360.0f;

      case YieldDurationPreset::Long:
        return 20.0f / 360.0f;

      case YieldDurationPreset::Custom:
        return bleedoutDuration;
    }

    return bleedoutDuration;
  }

  float Settings::GetMinFleeDuration() const {
    switch (yieldDurationPreset) {
      case YieldDurationPreset::Short:
        return 3.0f / 360.0f;

      case YieldDurationPreset::Medium:
        return 8.0f / 360.0f;

      case YieldDurationPreset::Long:
        return 15.0f / 360.0f;

      case YieldDurationPreset::Custom:
        return minFleeDuration;
    }

    return minFleeDuration;
  }

  float Settings::GetMaxFleeDuration() const {
    switch (yieldDurationPreset) {
      case YieldDurationPreset::Short:
        return  6.0f / 360.0f;

      case YieldDurationPreset::Medium:
        return 15.0f / 360.0f;

      case YieldDurationPreset::Long:
        return 30.0f / 360.0f;

      case YieldDurationPreset::Custom:
        return maxFleeDuration;
    }

    return maxFleeDuration;
  }

  float Settings::GetCowerDuration() const {
    switch (yieldDurationPreset) {
      case YieldDurationPreset::Short:
        return 15.0f / 360.0f;

      case YieldDurationPreset::Medium:
        return 45.0f / 360.0f;

      case YieldDurationPreset::Long:
        return 90.0f / 360.0f;

      case YieldDurationPreset::Custom:
        return cowerDuration;
    }

    return cowerDuration;
  }

  float Settings::GetRecoverDuration() const {
    switch (yieldDurationPreset) {
      case YieldDurationPreset::Short:
        return  15.0f / 360.0f;

      case YieldDurationPreset::Medium:
        return 45.0f / 360.0f;

      case YieldDurationPreset::Long:
        return 120.0f / 360.0f;

      case YieldDurationPreset::Custom:
        return recoverDuration;
    }

    return recoverDuration;
  }

  // Distance accessors (driven by yieldDurationPreset)
  float Settings::GetFleeDistance() const {
    switch (yieldDurationPreset) {
      case YieldDurationPreset::Short:
        return 5000.0f;

      case YieldDurationPreset::Medium:
        return 10000.0f;

      case YieldDurationPreset::Long:
        return 20000.0f;

      case YieldDurationPreset::Custom:
        return fleeDistance;
    }

    return fleeDistance;
  }

  float Settings::GetRecoverDistance() const {
    switch (yieldDurationPreset) {
      case YieldDurationPreset::Short:
        return  6000.0f;

      case YieldDurationPreset::Medium:
        return 12000.0f;

      case YieldDurationPreset::Long:
        return 24000.0f;

      case YieldDurationPreset::Custom:
        return recoverDistance;
    }

    return recoverDistance;
  }

  void Settings::ApplyYieldDurationPresetValues() {
    if (yieldDurationPreset == YieldDurationPreset::Custom)
      return;

    bleedoutDuration = GetBleedoutDuration();
    minFleeDuration = GetMinFleeDuration();
    maxFleeDuration = GetMaxFleeDuration();
    cowerDuration = GetCowerDuration();
    recoverDuration = GetRecoverDuration();
    fleeDistance = GetFleeDistance();
    recoverDistance = GetRecoverDistance();
  }

  // Settings
  void Settings::ResetAll() {
    *this = Settings{};
  }

  void Settings::ResetGeneral() {
    Settings def;

    modEnabled = def.modEnabled;
    enableLastStand = def.enableLastStand;
    maxPostYieldHitsBeforeLastStand = def.maxPostYieldHitsBeforeLastStand;
  }

  void Settings::ResetTimers() {
    Settings def;

    yieldDurationPreset = def.yieldDurationPreset;
    bleedoutDuration = def.bleedoutDuration;
    minFleeDuration = def.minFleeDuration;
    maxFleeDuration = def.maxFleeDuration;
    cowerDuration = def.cowerDuration;
    recoverDuration = def.recoverDuration;
    fleeDistance = def.fleeDistance;
    recoverDistance = def.recoverDistance;
  }

  void Settings::ResetFlee() {
    Settings def;

    minFleeDuration = def.minFleeDuration;
    maxFleeDuration = def.maxFleeDuration;
    safeDistance = def.safeDistance;
    fleeDistance = def.fleeDistance;
  }

  void Settings::ResetCower() {
    Settings def;

    cowerDuration = def.cowerDuration;
    cowerDelay = def.cowerDelay;
    abandonDistance = def.abandonDistance;
  }

  void Settings::ResetRecover() {
    Settings def;

    recoverDuration = def.recoverDuration;
    recoverDistance = def.recoverDistance;
  }

  void Settings::ResetYieldChance() {
    Settings def;

    yieldChancePreset = def.yieldChancePreset;
    healthThreshold = def.healthThreshold;
    levelRatio = def.levelRatio;
    allyCount = def.allyCount;
    luckFactor = def.luckFactor;
    minHitsBeforeBleedout = def.minHitsBeforeBleedout;
  }

  void Settings::ResetMisc() {
    Settings def;

    getUpDuration = def.getUpDuration;
    highFiveDelay = def.highFiveDelay;
    cowerDelay = def.cowerDelay;
    flushCombatDelay = def.flushCombatDelay;
  }

  void Settings::ResetExclusions() {
    Settings def;

    excludeEssential= def.excludeEssential;
    excludeProtected = def.excludeProtected;
    excludeSummoned = def.excludeSummoned;
    excludeChildren = def.excludeChildren;
    excludeAnimals = def.excludeAnimals;
    excludedRaces = def.excludedRaces;
    excludedFactions= def.excludedFactions;
    excludedNPCs = def.excludedNPCs;
  }

  Settings& Settings::Get() {
    static Settings instance;
    return instance;
  }
}
