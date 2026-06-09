#include "pch.h"

#include "Config/IniParser.h"
#include "Config/Settings.h"
#include "Config/Presets.h"

#include <SimpleIni.h>

namespace SG::Config::IniParser {
  using namespace SG::Config;

  namespace {
    // ---- Enum for section names ----
    constexpr auto S_GENERAL= "General";
    constexpr auto S_BASIC= "Basic";
    constexpr auto S_BLEEDOUT = "Bleedout";
    constexpr auto S_GETUP = "GetUp";
    constexpr auto S_FLEE = "Flee";
    constexpr auto S_COWER = "Cower";
    constexpr auto S_RECOVER = "Recover";
    constexpr auto S_MISC = "Misc";
    constexpr auto S_YIELDCHANCE = "YieldChance";
    constexpr auto S_EXCLUSIONS = "Exclusions";

  }

    std::string GetIniPath() {
    auto* plugin = SKSE::PluginDeclaration::GetSingleton();
    std::string path = "Data/SKSE/Plugins/";
    path += plugin->GetName();
    path += ".ini";

    return path;
  }

  bool Load() {
    auto& s = Settings::Get();
    const std::string path = GetIniPath();

    CSimpleIniA ini;
    ini.SetUnicode();
    ini.SetMultiKey(false);

    SI_Error rc = ini.LoadFile(path.c_str());
    if (rc < 0) {
      logger::info("Settings ini not found at '{}'. Creating with defaults.", path);
      Save();
      return false;
    }

    s.modEnabled = ini.GetBoolValue(S_GENERAL, "ModEnabled", s.modEnabled);
    s.enableLastStand = ini.GetBoolValue(S_GENERAL, "EnableLastStand", s.enableLastStand);

    // ---- Basic Presets ----
    s.yieldChancePreset = StringToYieldChancePreset(
      ini.GetValue(S_BASIC, "YieldChancePreset", "Balanced"));
    s.fleeDistancePreset = StringToFleeDistancePreset(
      ini.GetValue(S_BASIC, "FleeDistancePreset", "Mid"));
    s.cowerDurationPreset  = StringToCowerDurationPreset(
      ini.GetValue(S_BASIC, "CowerDurationPreset", "Mid"));
    s.recoveryDurationPreset = StringToRecoveryDurationPreset(
      ini.GetValue(S_BASIC, "RecoveryDurationPreset", "Mid"));

    // ---- Bleedout ----
    s.bleedoutDuration = static_cast<float>(
      ini.GetDoubleValue(S_BLEEDOUT, "BleedoutDuration", s.bleedoutDuration * 360.0) / 360.0);
    s.flushCombatDelay = static_cast<float>(
      ini.GetDoubleValue(S_BLEEDOUT, "FlushCombatDelay", s.flushCombatDelay * 360.0) / 360.0);

    // ---- GetUp ----
    s.getUpDuration = static_cast<float>(
      ini.GetDoubleValue(S_GETUP, "GetUpDuration", s.getUpDuration * 360.0) / 360.0);

    // ---- Flee ----
    s.minFleeDuration = static_cast<float>(
      ini.GetDoubleValue(S_FLEE, "MinFleeDuration", s.minFleeDuration * 360.0) / 360.0);
    s.maxFleeDuration = static_cast<float>(
      ini.GetDoubleValue(S_FLEE, "MaxFleeDuration", s.maxFleeDuration * 360.0) / 360.0);
    s.advSafeDistance = static_cast<float>(
      ini.GetDoubleValue(S_FLEE, "SafeDistance", s.advSafeDistance));
    s.advFleeFromDist = static_cast<float>(
      ini.GetDoubleValue(S_FLEE, "FleeFromDist", s.advFleeFromDist));
    s.advFleeToDist = static_cast<float>(
      ini.GetDoubleValue(S_FLEE, "FleeToDist", s.advFleeToDist));

    // ---- Cower ----
    s.advCowerDuration = static_cast<float>(
      ini.GetDoubleValue(S_COWER, "CowerDuration", s.advCowerDuration * 360.0) / 360.0);
    s.cowerDelay = static_cast<float>(
      ini.GetDoubleValue(S_COWER, "CowerDelay", s.cowerDelay * 360.0) / 360.0);
    s.abandonDistance = static_cast<float>(
      ini.GetDoubleValue(S_COWER, "AbandonDistance", s.abandonDistance));

    // ---- Recover ----
    s.advRecoverDuration = static_cast<float>(
      ini.GetDoubleValue(S_RECOVER, "RecoverDuration", s.advRecoverDuration * 360.0) / 360.0);
    s.advRecoverDistance = static_cast<float>(
      ini.GetDoubleValue(S_RECOVER, "RecoverDistance", s.advRecoverDistance));

    // ---- Misc ----
    s.highFiveDelay = static_cast<float>(
      ini.GetDoubleValue(S_MISC, "HighFiveDelay", s.highFiveDelay * 360.0) / 360.0);

    // ---- Yield Chance ----
    s.advYieldHealthThreshold = static_cast<float>(
      ini.GetDoubleValue(S_YIELDCHANCE, "HealthThreshold", s.advYieldHealthThreshold));
    s.advYieldLevelRatio = static_cast<float>(
      ini.GetDoubleValue(S_YIELDCHANCE, "LevelRatio", s.advYieldLevelRatio));
    s.advYieldAlliesCount = static_cast<int32_t>(
      ini.GetLongValue(S_YIELDCHANCE, "AlliesCount", s.advYieldAlliesCount));
    s.advYieldLuckFactor = static_cast<float>(
      ini.GetDoubleValue(S_YIELDCHANCE, "LuckFactor", s.advYieldLuckFactor));
    s.yieldMinHitsBeforeBleedout = static_cast<int32_t>(
      ini.GetLongValue(S_YIELDCHANCE, "MinHitsBeforeBleedout", s.yieldMinHitsBeforeBleedout));

    // ---- Post-Yield ----
    s.maxPostYieldHitsBeforeLastStand = static_cast<int32_t>(
      ini.GetLongValue(S_GENERAL, "MaxPostYieldHitsBeforeLastStand", s.maxPostYieldHitsBeforeLastStand));

    // ---- Exclusions ----
    s.excludeEssential = ini.GetBoolValue(
      S_EXCLUSIONS, "ExcludeEssential", s.excludeEssential
    );
    s.excludeProtected = ini.GetBoolValue(
      S_EXCLUSIONS, "ExcludeProtected", s.excludeProtected
    );
    s.excludeSummoned = ini.GetBoolValue(
      S_EXCLUSIONS, "ExcludeSummoned", s.excludeSummoned
    );
    s.excludeChildren = ini.GetBoolValue(
      S_EXCLUSIONS, "ExcludeChildren", s.excludeChildren
    );
    s.excludeAnimals = ini.GetBoolValue(
      S_EXCLUSIONS, "ExcludeAnimals", s.excludeAnimals
    );

    {
      const char* val = ini.GetValue(S_EXCLUSIONS, "ExcludedRaces");
      if (val) StringToFormIDSet(val, s.excludedRaces);
    }
    {
      const char* val = ini.GetValue(S_EXCLUSIONS, "ExcludedFactions");
      if (val) StringToFormIDSet(val, s.excludedFactions);
    }
    {
      const char* val = ini.GetValue(S_EXCLUSIONS, "ExcludedNPCs");
      if (val) StringToFormIDSet(val, s.excludedNPCs);
    }

    logger::info("Loaded settings from '{}'.", path);
    return true;
  }

  bool Save() {
    const auto& s = Settings::Get();
    const std::string path = GetIniPath();

    CSimpleIniA ini;
    ini.SetUnicode();
    ini.SetMultiKey(false);

    // Load existing first so we preserve comments / unknown keys
    ini.LoadFile(path.c_str());

    // ---- General ----
    ini.SetBoolValue(S_GENERAL, "ModEnabled", s.modEnabled);
    ini.SetBoolValue(S_GENERAL, "EnableLastStand", s.enableLastStand);
    ini.SetLongValue(S_GENERAL, "MaxPostYieldHitsBeforeLastStand",
      s.maxPostYieldHitsBeforeLastStand);

    // ---- Basic Presets ----
    ini.SetValue(S_BASIC, "YieldChancePreset",
      YieldChancePresetToString(s.yieldChancePreset));
    ini.SetValue(S_BASIC, "FleeDistancePreset",
      FleeDistancePresetToString(s.fleeDistancePreset));
    ini.SetValue(S_BASIC, "CowerDurationPreset",
      CowerDurationPresetToString(s.cowerDurationPreset));
    ini.SetValue(S_BASIC, "RecoveryDurationPreset",
      RecoveryDurationPresetToString(s.recoveryDurationPreset));

    // ---- Bleedout ----
    ini.SetDoubleValue(S_BLEEDOUT, "BleedoutDuration",
      s.bleedoutDuration * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_BLEEDOUT, "FlushCombatDelay",
      s.flushCombatDelay * 360.0, nullptr, "%.6f");

    // ---- GetUp ----
    ini.SetDoubleValue(S_GETUP, "GetUpDuration",
      s.getUpDuration * 360.0, nullptr, "%.6f");

    // ---- Flee ----
    ini.SetDoubleValue(S_FLEE, "MinFleeDuration",
      s.minFleeDuration * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_FLEE, "MaxFleeDuration",
      s.maxFleeDuration * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_FLEE, "SafeDistance", s.advSafeDistance, nullptr, "%.1f");
    ini.SetDoubleValue(S_FLEE, "FleeFromDist", s.advFleeFromDist, nullptr, "%.1f");
    ini.SetDoubleValue(S_FLEE, "FleeToDist", s.advFleeToDist, nullptr, "%.1f");

    // ---- Cower ----
    ini.SetDoubleValue(S_COWER, "CowerDuration",
      s.advCowerDuration * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_COWER, "CowerDelay",
      s.cowerDelay * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_COWER, "AbandonDistance", s.abandonDistance, nullptr, "%.1f");

    // ---- Recover ----
    ini.SetDoubleValue(S_RECOVER, "RecoverDuration",
      s.advRecoverDuration * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_RECOVER, "RecoverDistance",
      s.advRecoverDistance, nullptr, "%.1f");

    // ---- Misc ----
    ini.SetDoubleValue(S_MISC, "HighFiveDelay",
      s.highFiveDelay * 360.0, nullptr, "%.6f");

    // ---- Yield Chance ----
    ini.SetDoubleValue(S_YIELDCHANCE, "HealthThreshold",
      s.advYieldHealthThreshold, nullptr, "%.4f");
    ini.SetDoubleValue(S_YIELDCHANCE, "LevelRatio",
      s.advYieldLevelRatio, nullptr, "%.2f");
    ini.SetLongValue(S_YIELDCHANCE, "AlliesCount",
      s.advYieldAlliesCount);
    ini.SetDoubleValue(S_YIELDCHANCE, "LuckFactor",
      s.advYieldLuckFactor, nullptr, "%.4f");
    ini.SetLongValue(S_YIELDCHANCE, "MinHitsBeforeBleedout",
      s.yieldMinHitsBeforeBleedout);

    // ---- Exclusions ----
    ini.SetBoolValue(S_EXCLUSIONS, "ExcludeEssential", s.excludeEssential);
    ini.SetBoolValue(S_EXCLUSIONS, "ExcludeProtected", s.excludeProtected);
    ini.SetBoolValue(S_EXCLUSIONS, "ExcludeSummoned", s.excludeSummoned);
    ini.SetBoolValue(S_EXCLUSIONS, "ExcludeChildren", s.excludeChildren);
    ini.SetBoolValue(S_EXCLUSIONS, "ExcludeAnimals", s.excludeAnimals);

    ini.SetValue(S_EXCLUSIONS, "ExcludedRaces",
      FormIDSetToString(s.excludedRaces).c_str());
    ini.SetValue(S_EXCLUSIONS, "ExcludedFactions",
      FormIDSetToString(s.excludedFactions).c_str());
    ini.SetValue(S_EXCLUSIONS, "ExcludedNPCs",
      FormIDSetToString(s.excludedNPCs).c_str());

    SI_Error rc = ini.SaveFile(path.c_str());
    if (rc < 0) {
      logger::error("Failed to save settings to '{}'.", path);
      return false;
    }

    logger::info("Saved settings to '{}'.", path);
    return true;
  }

}
