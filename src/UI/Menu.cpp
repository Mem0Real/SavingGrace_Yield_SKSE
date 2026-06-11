#include "pch.h"

#include <filesystem>

#include "UI/Menu.h"

#include "Config/Settings.h"
#include "Config/Presets.h"
#include "Config/IniParser.h"
#include "UI/SKSEMenuFramework.h"

namespace SG::UI {
  namespace {

    // Label helpers
    const char* YieldChancePresetLabel(Config::YieldChancePreset p) {
      switch (p) {
        case Config::YieldChancePreset::Cowardly: return "Cowardly";
        case Config::YieldChancePreset::Balanced: return "Balanced";
        case Config::YieldChancePreset::Brave:    return "Brave";
        case Config::YieldChancePreset::Custom:   return "Custom";
      }

      return "Balanced";
    }

    const char* YieldDurationPresetLabel(Config::YieldDurationPreset p) {
      switch (p) {
        case Config::YieldDurationPreset::Short:  return "Short";
        case Config::YieldDurationPreset::Medium: return "Medium";
        case Config::YieldDurationPreset::Long:   return "Long";
        case Config::YieldDurationPreset::Custom: return "Custom";
      }

      return "Medium";
    }

    float GameDaysToSeconds(float days) { return days * 360.0f; }
    float SecondsToGameDays(float sec)  { return sec / 360.0f; }

    // Render: General
    void __stdcall RenderGeneral() {
      auto& s = Config::Settings::Get();

      ImGuiMCP::SeparatorText("Core Toggles");
      ImGuiMCP::Checkbox("Mod Active", &s.modEnabled);
      ImGuiMCP::Checkbox("Last Stand", &s.enableLastStand);

      ImGuiMCP::SeparatorText("Yield Chance");
      {
        int current = static_cast<int>(s.yieldChancePreset);
        const char* items[] = {
          YieldChancePresetLabel(Config::YieldChancePreset::Cowardly),
          YieldChancePresetLabel(Config::YieldChancePreset::Balanced),
          YieldChancePresetLabel(Config::YieldChancePreset::Brave),
          YieldChancePresetLabel(Config::YieldChancePreset::Custom)
        };
        if (ImGuiMCP::Combo("##YieldChancePreset", &current, items, 4)) {
          s.yieldChancePreset = static_cast<Config::YieldChancePreset>(current);
        }
      }

      ImGuiMCP::SeparatorText("Yield Duration");
      {
        int current = static_cast<int>(s.yieldDurationPreset);
        const char* items[] = {
          YieldDurationPresetLabel(Config::YieldDurationPreset::Short),
          YieldDurationPresetLabel(Config::YieldDurationPreset::Medium),
          YieldDurationPresetLabel(Config::YieldDurationPreset::Long),
          YieldDurationPresetLabel(Config::YieldDurationPreset::Custom)
        };
        if (ImGuiMCP::Combo("##YieldDurationPreset", &current, items, 4)) {
          s.yieldDurationPreset = static_cast<Config::YieldDurationPreset>(current);
        }
      }

      if (ImGuiMCP::Button("Reset All to Defaults"))
        s.ResetAll();

      ImGuiMCP::NewLine();
      if (ImGuiMCP::Button("Save Settings"))
        Config::IniParser::Save();

      ImGuiMCP::SameLine();
      if (ImGuiMCP::Button("Load Settings"))
        Config::IniParser::Load();
    }

    // Render: Custom Values (Timers)
    void __stdcall RenderTimers() {
      auto& s = Config::Settings::Get();
      bool isCustom = s.yieldDurationPreset == Config::YieldDurationPreset::Custom;

      ImGuiMCP::TextDisabled("Bleedout: %.1fs  |  Flee: %.1f–%.1fs  |  Cower: %.1fs  |  Recover: %.1fs",
        GameDaysToSeconds(s.GetBleedoutDuration()),
        GameDaysToSeconds(s.GetMinFleeDuration()),
        GameDaysToSeconds(s.GetMaxFleeDuration()),
        GameDaysToSeconds(s.GetCowerDuration()),
        GameDaysToSeconds(s.GetRecoverDuration()));

      if (isCustom) {
        ImGuiMCP::SeparatorText("Timers (Custom)");

        float v = GameDaysToSeconds(s.bleedoutDuration);
        if (ImGuiMCP::DragFloat("Bleedout Duration (s)", &v, 0.5f, 1.0f, 60.0f, "%.1f"))
          s.bleedoutDuration = SecondsToGameDays(std::max(v, 1.0f));

        v = GameDaysToSeconds(s.minFleeDuration);
        if (ImGuiMCP::DragFloat("Min Flee Duration (s)", &v, 0.5f, 1.0f, 60.0f, "%.1f"))
          s.minFleeDuration = SecondsToGameDays(std::max(v, 1.0f));

        v = GameDaysToSeconds(s.maxFleeDuration);
        if (ImGuiMCP::DragFloat("Max Flee Duration (s)", &v, 0.5f, 1.0f, 120.0f, "%.1f"))
          s.maxFleeDuration = SecondsToGameDays(std::max(v, 1.0f));

        v = GameDaysToSeconds(s.cowerDuration);
        if (ImGuiMCP::DragFloat("Cower Duration (s)", &v, 1.0f, 5.0f, 300.0f, "%.1f"))
          s.cowerDuration = SecondsToGameDays(std::max(v, 5.0f));

        v = GameDaysToSeconds(s.recoverDuration);
        if (ImGuiMCP::DragFloat("Recover Duration (s)", &v, 1.0f, 10.0f, 600.0f, "%.1f"))
          s.recoverDuration = SecondsToGameDays(std::max(v, 10.0f));

        ImGuiMCP::NewLine();
        if (ImGuiMCP::Button("Restore Defaults")) s.ResetTimers();
      }
    }

    // Render: Custom Values (Distances)
    void __stdcall RenderDistances() {
      auto& s = Config::Settings::Get();
      bool isCustom = s.yieldDurationPreset == Config::YieldDurationPreset::Custom;

      ImGuiMCP::TextDisabled("Flee: %.0f  |  Recover: %.0f",
        s.GetFleeDistance(), s.GetRecoverDistance());

      if (isCustom) {
        ImGuiMCP::SeparatorText("Distances (Custom)");
        ImGuiMCP::DragFloat("Flee Distance", &s.fleeDistance, 50.0f, 100.0f, 50000.0f, "%.0f");
        ImGuiMCP::DragFloat("Recover Distance", &s.recoverDistance, 50.0f, 100.0f, 50000.0f, "%.0f");

        ImGuiMCP::NewLine();
        if (ImGuiMCP::Button("Restore Defaults")) s.ResetTimers();
      }
    }

    // Render: Yield Chance advanced
    void __stdcall RenderYieldChance() {
      auto& s = Config::Settings::Get();
      auto cfg = s.GetYieldChanceConfig();
      bool isCustom = s.yieldChancePreset == Config::YieldChancePreset::Custom;

      ImGuiMCP::TextDisabled("Health: %.0f%%  |  Level: %.1f×  |  Allies: %d  |  Luck: %.2f",
        cfg.healthThreshold * 100.0f, cfg.levelRatio, cfg.allyCount, cfg.luckFactor);

      if (isCustom) {
        ImGuiMCP::SeparatorText("Values (Custom)");

        if (ImGuiMCP::DragFloat("Health Threshold", &s.healthThreshold, 0.01f, 0.01f, 1.0f, "%.2f"))
          s.yieldChancePreset = Config::YieldChancePreset::Custom;
        if (ImGuiMCP::DragFloat("Level Ratio", &s.levelRatio, 0.1f, 0.1f, 5.0f, "%.1f"))
          s.yieldChancePreset = Config::YieldChancePreset::Custom;
        if (ImGuiMCP::DragInt("Nearby Allies", &s.allyCount, 0.5f, 0, 10, "%d"))
          s.yieldChancePreset = Config::YieldChancePreset::Custom;
        if (ImGuiMCP::DragFloat("Luck Factor", &s.luckFactor, 0.05f, 0.0f, 1.0f, "%.2f"))
          s.yieldChancePreset = Config::YieldChancePreset::Custom;

        ImGuiMCP::NewLine();
        if (ImGuiMCP::Button("Restore Defaults")) s.ResetYieldChance();
      }
    }

    // Render: Slightly Advanced entries
    void __stdcall RenderAdvanced() {
      auto& s = Config::Settings::Get();

      ImGuiMCP::SeparatorText("Flee");
      if (ImGuiMCP::DragFloat("Min Duration (s)", &s.minFleeDuration, 0.5f, 1.0f, 60.0f, "%.1f"))
        s.yieldDurationPreset = Config::YieldDurationPreset::Custom;
      if (ImGuiMCP::DragFloat("Max Duration (s)", &s.maxFleeDuration, 0.5f, 1.0f, 120.0f, "%.1f"))
        s.yieldDurationPreset = Config::YieldDurationPreset::Custom;
      if (ImGuiMCP::DragFloat("Min Distance", &s.safeDistance, 10.0f, 0.0f, 5000.0f, "%.0f"))
        s.yieldDurationPreset = Config::YieldDurationPreset::Custom;
      if (ImGuiMCP::DragFloat("Flee Distance", &s.fleeDistance, 50.0f, 100.0f, 50000.0f, "%.0f"))
        s.yieldDurationPreset = Config::YieldDurationPreset::Custom;
      if (ImGuiMCP::Button("Restore Flee Defaults")) s.ResetFlee();

      ImGuiMCP::SeparatorText("Cower");
      if (ImGuiMCP::DragFloat("Duration (s)##Cower", &s.cowerDuration, 1.0f, 5.0f, 300.0f, "%.1f"))
        s.yieldDurationPreset = Config::YieldDurationPreset::Custom;
      if (ImGuiMCP::DragFloat("Abandon Distance", &s.abandonDistance, 10.0f, 0.0f, 5000.0f, "%.0f"))
        s.yieldDurationPreset = Config::YieldDurationPreset::Custom;
      if (ImGuiMCP::Button("Restore Cower Defaults")) s.ResetCower();

      ImGuiMCP::SeparatorText("Recover");
      if (ImGuiMCP::DragFloat("Duration (s)##Recover", &s.recoverDuration, 1.0f, 10.0f, 600.0f, "%.1f"))
        s.yieldDurationPreset = Config::YieldDurationPreset::Custom;
      if (ImGuiMCP::DragFloat("Distance", &s.recoverDistance, 50.0f, 100.0f, 50000.0f, "%.0f"))
        s.yieldDurationPreset = Config::YieldDurationPreset::Custom;
      if (ImGuiMCP::Button("Restore Recover Defaults")) s.ResetRecover();
    }

    // Render: Misc
    void __stdcall RenderMisc() {
      auto& s = Config::Settings::Get();

      ImGuiMCP::SeparatorText("Post-Yield");
      ImGuiMCP::DragInt("Max Hits Before Last Stand", &s.maxPostYieldHitsBeforeLastStand, 0.5f, 1, 20, "%d");
      ImGuiMCP::DragInt("Min Hits Before Bleedout",   &s.minHitsBeforeBleedout, 0.5f, 1, 20, "%d");

      ImGuiMCP::SeparatorText("Timers");
      {
        float v = GameDaysToSeconds(s.getUpDuration);
        if (ImGuiMCP::DragFloat("GetUp Duration (s)", &v, 0.25f, 0.5f, 30.0f, "%.1f"))
          s.getUpDuration = SecondsToGameDays(std::max(v, 0.5f));
      }
      {
        float v = GameDaysToSeconds(s.highFiveDelay);
        if (ImGuiMCP::DragFloat("High-Five Delay (s)", &v, 0.1f, 0.0f, 30.0f, "%.1f"))
          s.highFiveDelay = SecondsToGameDays(std::max(v, 0.0f));
      }
      {
        float v = GameDaysToSeconds(s.flushCombatDelay);
        if (ImGuiMCP::DragFloat("Flush Combat Delay (s)", &v, 0.1f, 0.5f, 30.0f, "%.1f"))
          s.flushCombatDelay = SecondsToGameDays(std::max(v, 0.5f));
      }
      {
        float v = GameDaysToSeconds(s.cowerDelay);
        if (ImGuiMCP::DragFloat("Cower Delay (s)", &v, 0.1f, 0.0f, 30.0f, "%.1f"))
          s.cowerDelay = SecondsToGameDays(std::max(v, 0.0f));
      }

      if (ImGuiMCP::Button("Restore Defaults")) s.ResetMisc();
    }

    // Render: Exclusions
    void __stdcall RenderExclusions() {
      auto& s = Config::Settings::Get();

      ImGuiMCP::SeparatorText("Exclusion Filters");
      ImGuiMCP::Checkbox("Exclude Essential", &s.excludeEssential);
      ImGuiMCP::Checkbox("Exclude Protected", &s.excludeProtected);
      ImGuiMCP::Checkbox("Exclude Summoned",  &s.excludeSummoned);
      ImGuiMCP::Checkbox("Exclude Children",  &s.excludeChildren);
      ImGuiMCP::Checkbox("Exclude Animals",   &s.excludeAnimals);

      if (ImGuiMCP::Button("Restore Defaults")) s.ResetExclusions();

      ImGuiMCP::SeparatorText("Form ID Exclusions (read-only)");
      ImGuiMCP::TextWrapped("Excluded Races: %zu entries",    s.excludedRaces.size());
      ImGuiMCP::TextWrapped("Excluded Factions: %zu entries", s.excludedFactions.size());
      ImGuiMCP::TextWrapped("Excluded NPCs: %zu entries",     s.excludedNPCs.size());
      ImGuiMCP::TextDisabled("Edit these via the INI file.");
    }
  }

  // Registration
  void RegisterSettingsUI() {
    if (!SKSEMenuFramework::IsInstalled()) {
      logger::info("SKSEMenuFramework not installed; skipping UI registration.");
      return;
    }

    auto* plugin = SKSE::PluginDeclaration::GetSingleton();
    SKSEMenuFramework::SetSection(std::string(plugin->GetName()));

    SKSEMenuFramework::AddSectionItem("General",           RenderGeneral);
    SKSEMenuFramework::AddSectionItem("Timers",            RenderTimers);
    SKSEMenuFramework::AddSectionItem("Distances",         RenderDistances);
    SKSEMenuFramework::AddSectionItem("Yield Chance",      RenderYieldChance);
    SKSEMenuFramework::AddSectionItem("Advanced",          RenderAdvanced);
    SKSEMenuFramework::AddSectionItem("Misc",              RenderMisc);
    SKSEMenuFramework::AddSectionItem("Exclusions",        RenderExclusions);

    logger::info("Settings UI registered with SKSEMenuFramework.");
  }
}
