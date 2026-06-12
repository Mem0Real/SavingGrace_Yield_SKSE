#include "pch.h"

#include "Config/IniParser.h"
#include "Config/Settings.h"
#include "Config/Presets.h"

#include <SimpleIni.h>

namespace SG::Config::IniParser {
  using namespace SG::Config;

  namespace {
    constexpr auto S_GENERAL     = "General";
    constexpr auto S_BASIC       = "Basic";
    constexpr auto S_TIMERS      = "Timers";
    constexpr auto S_DISTANCES   = "Distances";
    constexpr auto S_YIELDCHANCE = "YieldChance";
    constexpr auto S_MISC        = "Misc";
    constexpr auto S_EXCLUSIONS  = "Exclusions";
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

    s.modEnabled    = ini.GetBoolValue(S_GENERAL, "ModEnabled", s.modEnabled);
    s.enableLastStand = ini.GetBoolValue(S_GENERAL, "EnableLastStand", s.enableLastStand);

    // Presets
    s.yieldChancePreset = StringToYieldChancePreset(
      ini.GetValue(S_BASIC, "YieldChancePreset", "Balanced"));
    s.yieldDurationPreset = StringToYieldDurationPreset(
      ini.GetValue(S_BASIC, "YieldDurationPreset", "Medium"));

    // Timers
    s.bleedoutDuration = static_cast<float>(
      ini.GetDoubleValue(S_TIMERS, "BleedoutDuration", s.bleedoutDuration * 360.0) / 360.0);
    s.minFleeDuration = static_cast<float>(
      ini.GetDoubleValue(S_TIMERS, "MinFleeDuration", s.minFleeDuration * 360.0) / 360.0);
    s.maxFleeDuration = static_cast<float>(
      ini.GetDoubleValue(S_TIMERS, "MaxFleeDuration", s.maxFleeDuration * 360.0) / 360.0);
    s.cowerDuration = static_cast<float>(
      ini.GetDoubleValue(S_TIMERS, "CowerDuration", s.cowerDuration * 360.0) / 360.0);
    s.recoverDuration = static_cast<float>(
      ini.GetDoubleValue(S_TIMERS, "RecoverDuration", s.recoverDuration * 360.0) / 360.0);
    s.getUpDuration = static_cast<float>(
      ini.GetDoubleValue(S_TIMERS, "GetUpDuration", s.getUpDuration * 360.0) / 360.0);
    s.highFiveDelay = static_cast<float>(
      ini.GetDoubleValue(S_TIMERS, "HighFiveDelay", s.highFiveDelay * 360.0) / 360.0);
    s.cowerDelay = static_cast<float>(
      ini.GetDoubleValue(S_TIMERS, "CowerDelay", s.cowerDelay * 360.0) / 360.0);
    s.flushCombatDelay = static_cast<float>(
      ini.GetDoubleValue(S_TIMERS, "FlushCombatDelay", s.flushCombatDelay * 360.0) / 360.0);

    // Distances
    s.fleeDistance = static_cast<float>(
      ini.GetDoubleValue(S_DISTANCES, "FleeDistance", s.fleeDistance));
    s.recoverDistance = static_cast<float>(
      ini.GetDoubleValue(S_DISTANCES, "RecoverDistance", s.recoverDistance));
    s.safeDistance = static_cast<float>(
      ini.GetDoubleValue(S_DISTANCES, "SafeDistance", s.safeDistance));
    s.abandonDistance = static_cast<float>(
      ini.GetDoubleValue(S_DISTANCES, "AbandonDistance", s.abandonDistance));

    // Yield Chance advanced
    s.healthThreshold = static_cast<float>(
      ini.GetDoubleValue(S_YIELDCHANCE, "HealthThreshold", s.healthThreshold));
    s.levelRatio = static_cast<float>(
      ini.GetDoubleValue(S_YIELDCHANCE, "LevelRatio", s.levelRatio));
    s.allyCount = static_cast<int32_t>(
      ini.GetLongValue(S_YIELDCHANCE, "AlliesCount", s.allyCount));
    s.luckFactor = static_cast<float>(
      ini.GetDoubleValue(S_YIELDCHANCE, "LuckFactor", s.luckFactor));
    s.minHitsBeforeBleedout = static_cast<int32_t>(
      ini.GetLongValue(S_YIELDCHANCE, "MinHitsBeforeBleedout", s.minHitsBeforeBleedout));

    // Post-Yield
    s.maxPostYieldHitsBeforeLastStand = static_cast<int32_t>(
      ini.GetLongValue(S_GENERAL, "MaxPostYieldHitsBeforeLastStand", s.maxPostYieldHitsBeforeLastStand));

    // Exclusions
    s.excludeEssential = ini.GetBoolValue(S_EXCLUSIONS, "ExcludeEssential", s.excludeEssential);
    s.excludeProtected = ini.GetBoolValue(S_EXCLUSIONS, "ExcludeProtected", s.excludeProtected);
    s.excludeSummoned  = ini.GetBoolValue(S_EXCLUSIONS, "ExcludeSummoned", s.excludeSummoned);
    s.excludeChildren  = ini.GetBoolValue(S_EXCLUSIONS, "ExcludeChildren", s.excludeChildren);
    s.excludeAnimals   = ini.GetBoolValue(S_EXCLUSIONS, "ExcludeAnimals", s.excludeAnimals);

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
    ini.LoadFile(path.c_str());

    ini.SetBoolValue(S_GENERAL, "ModEnabled", s.modEnabled);
    ini.SetBoolValue(S_GENERAL, "EnableLastStand", s.enableLastStand);
    ini.SetLongValue(S_GENERAL, "MaxPostYieldHitsBeforeLastStand", s.maxPostYieldHitsBeforeLastStand);

    ini.SetValue(S_BASIC, "YieldChancePreset", YieldChancePresetToString(s.yieldChancePreset));
    ini.SetValue(S_BASIC, "YieldDurationPreset", YieldDurationPresetToString(s.yieldDurationPreset));

    ini.SetDoubleValue(S_TIMERS, "BleedoutDuration",    s.GetBleedoutDuration() * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_TIMERS, "MinFleeDuration",     s.GetMinFleeDuration() * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_TIMERS, "MaxFleeDuration",     s.GetMaxFleeDuration() * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_TIMERS, "CowerDuration",       s.GetCowerDuration() * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_TIMERS, "RecoverDuration",     s.GetRecoverDuration() * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_TIMERS, "GetUpDuration",       s.getUpDuration * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_TIMERS, "HighFiveDelay",       s.highFiveDelay * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_TIMERS, "CowerDelay",          s.cowerDelay * 360.0, nullptr, "%.6f");
    ini.SetDoubleValue(S_TIMERS, "FlushCombatDelay",    s.flushCombatDelay * 360.0, nullptr, "%.6f");

    ini.SetDoubleValue(S_DISTANCES, "FleeDistance",     s.GetFleeDistance(), nullptr, "%.1f");
    ini.SetDoubleValue(S_DISTANCES, "RecoverDistance",  s.GetRecoverDistance(), nullptr, "%.1f");
    ini.SetDoubleValue(S_DISTANCES, "SafeDistance",     s.safeDistance, nullptr, "%.1f");
    ini.SetDoubleValue(S_DISTANCES, "AbandonDistance",  s.abandonDistance, nullptr, "%.1f");

    {
      auto yc = s.GetYieldChanceConfig();
      ini.SetDoubleValue(S_YIELDCHANCE, "HealthThreshold", yc.healthThreshold, nullptr, "%.4f");
      ini.SetDoubleValue(S_YIELDCHANCE, "LevelRatio",      yc.levelRatio, nullptr, "%.2f");
      ini.SetLongValue(S_YIELDCHANCE,   "AlliesCount",     yc.allyCount);
      ini.SetDoubleValue(S_YIELDCHANCE, "LuckFactor",      yc.luckFactor, nullptr, "%.4f");
    }
    ini.SetLongValue(S_YIELDCHANCE,   "MinHitsBeforeBleedout", s.minHitsBeforeBleedout);

    ini.SetBoolValue(S_EXCLUSIONS, "ExcludeEssential", s.excludeEssential);
    ini.SetBoolValue(S_EXCLUSIONS, "ExcludeProtected", s.excludeProtected);
    ini.SetBoolValue(S_EXCLUSIONS, "ExcludeSummoned",  s.excludeSummoned);
    ini.SetBoolValue(S_EXCLUSIONS, "ExcludeChildren",  s.excludeChildren);
    ini.SetBoolValue(S_EXCLUSIONS, "ExcludeAnimals",   s.excludeAnimals);

    ini.SetValue(S_EXCLUSIONS, "ExcludedRaces",    FormIDSetToString(s.excludedRaces).c_str());
    ini.SetValue(S_EXCLUSIONS, "ExcludedFactions", FormIDSetToString(s.excludedFactions).c_str());
    ini.SetValue(S_EXCLUSIONS, "ExcludedNPCs",     FormIDSetToString(s.excludedNPCs).c_str());

    SI_Error rc = ini.SaveFile(path.c_str());
    if (rc < 0) {
      logger::error("Failed to save settings to '{}'.", path);
      return false;
    }

    logger::info("Saved settings to '{}'.", path);
    return true;
  }
}
