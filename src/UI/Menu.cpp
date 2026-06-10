#include "pch.h"

#include <filesystem>

#include "UI/Menu.h"

#include "Config/Settings.h"
#include "Config/Presets.h"
#include "Config/IniParser.h"
#include "UI/SKSEMenuFramework.h"

namespace SG::UI {
  namespace {

    // Helpers
    const char* YieldChancePresetLabel(SG::Config::YieldChancePreset p) {
      switch (p) {
        case SG::Config::YieldChancePreset::Cowardly:  return "Cowardly";
        case SG::Config::YieldChancePreset::Balanced:  return "Balanced";
        case SG::Config::YieldChancePreset::Brave:     return "Brave";
        case SG::Config::YieldChancePreset::Realistic: return "Realistic";
        case SG::Config::YieldChancePreset::Custom:    return "Custom";
      }

      return "Balanced";
    }

    const char* FleeDistancePresetLabel(SG::Config::FleeDistancePreset p) {
      switch (p) {
        case SG::Config::FleeDistancePreset::None:   return "None";
        case SG::Config::FleeDistancePreset::Short:  return "Short";
        case SG::Config::FleeDistancePreset::Mid:    return "Mid";
        case SG::Config::FleeDistancePreset::Far:    return "Far";
        case SG::Config::FleeDistancePreset::Custom: return "Custom";
      }

      return "Mid";
    }

    const char* CowerDurationPresetLabel(SG::Config::CowerDurationPreset p) {
      switch (p) {
        case SG::Config::CowerDurationPreset::Short:  return "Short (15s)";
        case SG::Config::CowerDurationPreset::Mid:    return "Mid (45s)";
        case SG::Config::CowerDurationPreset::Long:   return "Long (90s)";
        case SG::Config::CowerDurationPreset::Custom: return "Custom";
      }

      return "Mid (45s)";
    }

    const char* RecoveryDurationPresetLabel(SG::Config::RecoveryDurationPreset p) {
      switch (p) {
        case SG::Config::RecoveryDurationPreset::Short:  return "Short (30s)";
        case SG::Config::RecoveryDurationPreset::Mid:    return "Mid (120s)";
        case SG::Config::RecoveryDurationPreset::Long:   return "Long (300s)";
        case SG::Config::RecoveryDurationPreset::Custom: return "Custom";
      }

      return "Mid (120s)";
    }

    // Converts game-time in fractional days to seconds for display
    float GameDaysToSeconds(float days) { return days * 360.0f; }
    float SecondsToGameDays(float sec) { return sec / 360.0f; }

    // Render Functions

    void __stdcall RenderGeneral() {
      auto& s = SG::Config::Settings::Get();

      ImGuiMCP::SeparatorText("Core Toggles");
      ImGuiMCP::Checkbox("Mod Enabled", &s.modEnabled);
      ImGuiMCP::Checkbox("Enable Last Stand", &s.enableLastStand);

      ImGuiMCP::SeparatorText("Post-Yield");
      ImGuiMCP::DragInt("Max Hits Before Last Stand", &s.maxPostYieldHitsBeforeLastStand, 0.5f, 1, 20, "%d");

      if (ImGuiMCP::Button("Restore Defaults")) {
        s.ResetGeneral();
      }
    }

    void __stdcall RenderPresets() {
      auto& s = SG::Config::Settings::Get();

      ImGuiMCP::SeparatorText("Yield Chance Preset");
      {
        int current = static_cast<int>(s.yieldChancePreset);
        const char* items[] = {
          YieldChancePresetLabel(SG::Config::YieldChancePreset::Cowardly),
          YieldChancePresetLabel(SG::Config::YieldChancePreset::Balanced),
          YieldChancePresetLabel(SG::Config::YieldChancePreset::Brave),
          YieldChancePresetLabel(SG::Config::YieldChancePreset::Realistic),
          YieldChancePresetLabel(SG::Config::YieldChancePreset::Custom)
        };
        if (ImGuiMCP::Combo("##YieldChancePreset", &current, items, 5)) {
          s.yieldChancePreset = static_cast<SG::Config::YieldChancePreset>(current);
        }
      }

      ImGuiMCP::SeparatorText("Flee Distance Preset");
      {
        int current = static_cast<int>(s.fleeDistancePreset);
        const char* items[] = {
          FleeDistancePresetLabel(SG::Config::FleeDistancePreset::None),
          FleeDistancePresetLabel(SG::Config::FleeDistancePreset::Short),
          FleeDistancePresetLabel(SG::Config::FleeDistancePreset::Mid),
          FleeDistancePresetLabel(SG::Config::FleeDistancePreset::Far),
          FleeDistancePresetLabel(SG::Config::FleeDistancePreset::Custom)
        };
        if (ImGuiMCP::Combo("##FleeDistancePreset", &current, items, 5)) {
          s.fleeDistancePreset = static_cast<SG::Config::FleeDistancePreset>(current);
        }
      }

      ImGuiMCP::SeparatorText("Cower Duration Preset");
      {
        int current = static_cast<int>(s.cowerDurationPreset);
        const char* items[] = {
          CowerDurationPresetLabel(SG::Config::CowerDurationPreset::Short),
          CowerDurationPresetLabel(SG::Config::CowerDurationPreset::Mid),
          CowerDurationPresetLabel(SG::Config::CowerDurationPreset::Long),
          CowerDurationPresetLabel(SG::Config::CowerDurationPreset::Custom)
        };
        if (ImGuiMCP::Combo("##CowerDurationPreset", &current, items, 4)) {
          s.cowerDurationPreset = static_cast<SG::Config::CowerDurationPreset>(current);
        }
      }

      ImGuiMCP::SeparatorText("Recovery Duration Preset");
      {
        int current = static_cast<int>(s.recoveryDurationPreset);
        const char* items[] = {
          RecoveryDurationPresetLabel(SG::Config::RecoveryDurationPreset::Short),
          RecoveryDurationPresetLabel(SG::Config::RecoveryDurationPreset::Mid),
          RecoveryDurationPresetLabel(SG::Config::RecoveryDurationPreset::Long),
          RecoveryDurationPresetLabel(SG::Config::RecoveryDurationPreset::Custom)
        };
        if (ImGuiMCP::Combo("##RecoveryDurationPreset", &current, items, 4)) {
          s.recoveryDurationPreset = static_cast<SG::Config::RecoveryDurationPreset>(current);
        }
      }
    }

    void __stdcall RenderBleedout() {
      auto& s = SG::Config::Settings::Get();

      float bleedoutSec = GameDaysToSeconds(s.bleedoutDuration);
      if (ImGuiMCP::DragFloat("Bleedout Duration (s)", &bleedoutSec, 0.5f, 1.0f, 60.0f, "%.1f")) {
        s.bleedoutDuration = SecondsToGameDays(std::max(bleedoutSec, 1.0f));
      }

      float flushSec = GameDaysToSeconds(s.flushCombatDelay);
      if (ImGuiMCP::DragFloat("Flush Combat Delay (s)", &flushSec, 0.1f, 0.5f, 30.0f, "%.1f")) {
        s.flushCombatDelay = SecondsToGameDays(std::max(flushSec, 0.5f));
      }

      if (ImGuiMCP::Button("Restore Defaults")) {
        s.ResetBleedout();
      }
    }

    void __stdcall RenderGetUp() {
      auto& s = SG::Config::Settings::Get();

      float getUpSec = GameDaysToSeconds(s.getUpDuration);
      if (ImGuiMCP::DragFloat("GetUp Duration (s)", &getUpSec, 0.25f, 0.5f, 30.0f, "%.1f")) {
        s.getUpDuration = SecondsToGameDays(std::max(getUpSec, 0.5f));
      }

      if (ImGuiMCP::Button("Restore Defaults")) {
        s.ResetGetUp();
      }
    }

    void __stdcall RenderFlee() {
      auto& s = SG::Config::Settings::Get();
      bool isCustom = s.fleeDistancePreset == SG::Config::FleeDistancePreset::Custom;

      ImGuiMCP::TextDisabled("Min Duration: %.1fs  |  Max Duration: %.1fs",
        GameDaysToSeconds(s.GetMinFleeDuration()),
        GameDaysToSeconds(s.GetMaxFleeDuration()));
      ImGuiMCP::TextDisabled("From Dist: %.0f  |  To Dist: %.0f  |  Safe Dist: %.0f",
        s.GetFleeDistances().first, s.GetFleeDistances().second, s.GetSafeDistance());

      if (isCustom) {
        ImGuiMCP::SeparatorText("Advanced (Custom)");

        float minSec = GameDaysToSeconds(s.minFleeDuration);
        if (ImGuiMCP::DragFloat("Min Flee Duration (s)", &minSec, 0.5f, 2.0f, 60.0f, "%.1f")) {
          s.minFleeDuration = SecondsToGameDays(std::max(minSec, 2.0f));
        }

        float maxSec = GameDaysToSeconds(s.maxFleeDuration);
        if (ImGuiMCP::DragFloat("Max Flee Duration (s)", &maxSec, 0.5f, 2.0f, 120.0f, "%.1f")) {
          s.maxFleeDuration = SecondsToGameDays(std::max(maxSec, 2.0f));
        }

        ImGuiMCP::DragFloat("Safe Distance", &s.advSafeDistance, 10.0f, 0.0f, 5000.0f, "%.0f");
        ImGuiMCP::DragFloat("Flee From Distance", &s.advFleeFromDist, 50.0f, 100.0f, 50000.0f, "%.0f");
        ImGuiMCP::DragFloat("Flee To Distance", &s.advFleeToDist, 50.0f, 100.0f, 50000.0f, "%.0f");

        ImGuiMCP::NewLine();
        if (ImGuiMCP::Button("Restore Defaults")) {
          s.ResetFlee();
        }
      }
    }

    void __stdcall RenderCower() {
      auto& s = SG::Config::Settings::Get();
      bool isCustom = s.cowerDurationPreset == SG::Config::CowerDurationPreset::Custom;

      ImGuiMCP::TextDisabled("Duration: %.1fs  |  Delay: %.1fs  |  Abandon: %.0f",
        GameDaysToSeconds(s.GetCowerDuration()),
        GameDaysToSeconds(s.cowerDelay),
        s.abandonDistance);

      if (isCustom) {
        ImGuiMCP::SeparatorText("Advanced (Custom)");

        float cowerSec = GameDaysToSeconds(s.advCowerDuration);
        if (ImGuiMCP::DragFloat("Cower Duration (s)", &cowerSec, 1.0f, 5.0f, 300.0f, "%.1f")) {
          s.advCowerDuration = SecondsToGameDays(std::max(cowerSec, 5.0f));
        }

        float delaySec = GameDaysToSeconds(s.cowerDelay);
        if (ImGuiMCP::DragFloat("Cower Delay (s)", &delaySec, 0.1f, 0.0f, 30.0f, "%.1f")) {
          s.cowerDelay = SecondsToGameDays(std::max(delaySec, 0.0f));
        }

        ImGuiMCP::DragFloat("Abandon Distance", &s.abandonDistance, 10.0f, 0.0f, 5000.0f, "%.0f");

        ImGuiMCP::NewLine();
        if (ImGuiMCP::Button("Restore Defaults")) {
          s.ResetCower();
        }
      }
    }

    void __stdcall RenderRecover() {
      auto& s = SG::Config::Settings::Get();
      bool isCustom = s.recoveryDurationPreset == SG::Config::RecoveryDurationPreset::Custom;

      ImGuiMCP::TextDisabled("Duration: %.1fs  |  Distance: %.0f",
        GameDaysToSeconds(s.GetRecoverDuration()),
        s.GetRecoverDistance());

      if (isCustom) {
        ImGuiMCP::SeparatorText("Advanced (Custom)");

        float recoverSec = GameDaysToSeconds(s.advRecoverDuration);
        if (ImGuiMCP::DragFloat("Recover Duration (s)", &recoverSec, 1.0f, 10.0f, 600.0f, "%.1f")) {
          s.advRecoverDuration = SecondsToGameDays(std::max(recoverSec, 10.0f));
        }

        ImGuiMCP::DragFloat("Recover Distance", &s.advRecoverDistance, 50.0f, 100.0f, 50000.0f, "%.0f");

        ImGuiMCP::NewLine();
        if (ImGuiMCP::Button("Restore Defaults")) {
          s.ResetRecover();
        }
      }
    }

    void __stdcall RenderYieldChance() {
      auto& s = SG::Config::Settings::Get();

      auto cfg = s.GetYieldChanceConfig();
      bool isCustom = s.yieldChancePreset == SG::Config::YieldChancePreset::Custom;

      ImGuiMCP::TextDisabled("Health: %.0f%%  |  Level: %.1f×  |  Allies: %d  |  Luck: %.2f",
        cfg.healthThreshold * 100.0f, cfg.levelRatio, cfg.allyCount, cfg.luckFactor);

      if (isCustom) {
        ImGuiMCP::SeparatorText("Advanced (Custom)");
        ImGuiMCP::DragFloat("Health Threshold", &s.advYieldHealthThreshold, 0.01f, 0.01f, 1.0f, "%.2f");
        ImGuiMCP::DragFloat("Level Ratio", &s.advYieldLevelRatio, 0.1f, 0.1f, 5.0f, "%.1f");
        ImGuiMCP::DragInt("Nearby Allies", &s.advYieldAlliesCount, 0.5f, 0, 10, "%d");
        ImGuiMCP::DragFloat("Luck Factor", &s.advYieldLuckFactor, 0.05f, 0.0f, 1.0f, "%.2f");

        ImGuiMCP::NewLine();
        if (ImGuiMCP::Button("Restore Defaults")) {
          s.ResetYieldChance();
        }
      }

      ImGuiMCP::SeparatorText("Other");
      ImGuiMCP::DragInt("Min Hits Before Bleedout", &s.yieldMinHitsBeforeBleedout, 0.5f, 1, 20, "%d");
    }

    void __stdcall RenderMisc() {
      auto& s = SG::Config::Settings::Get();

      float hfSec = GameDaysToSeconds(s.highFiveDelay);
      if (ImGuiMCP::DragFloat("High-Five Delay (s)", &hfSec, 0.1f, 0.0f, 30.0f, "%.1f")) {
        s.highFiveDelay = SecondsToGameDays(std::max(hfSec, 0.0f));
      }

      if (ImGuiMCP::Button("Restore Defaults")) {
        s.ResetMisc();
      }
    }

    void __stdcall RenderExclusions() {
      auto& s = SG::Config::Settings::Get();

      ImGuiMCP::SeparatorText("Exclusion Filters");
      ImGuiMCP::Checkbox("Exclude Essential", &s.excludeEssential);
      ImGuiMCP::Checkbox("Exclude Protected", &s.excludeProtected);
      ImGuiMCP::Checkbox("Exclude Summoned", &s.excludeSummoned);
      ImGuiMCP::Checkbox("Exclude Children", &s.excludeChildren);
      ImGuiMCP::Checkbox("Exclude Animals", &s.excludeAnimals);

      if (ImGuiMCP::Button("Restore Defaults")) {
        s.ResetExclusions();
      }

      ImGuiMCP::SeparatorText("Form ID Exclusions (read-only in UI)");
      ImGuiMCP::TextWrapped("Excluded Races: %zu entries", s.excludedRaces.size());
      ImGuiMCP::TextWrapped("Excluded Factions: %zu entries", s.excludedFactions.size());
      ImGuiMCP::TextWrapped("Excluded NPCs: %zu entries", s.excludedNPCs.size());
      ImGuiMCP::TextDisabled("Edit these via the INI file.");
    }
  }

  void RegisterSettingsUI() {
    if (!SKSEMenuFramework::IsInstalled()) {
      logger::info("SKSEMenuFramework not installed; skipping UI registration.");
      return;
    }

    auto* plugin = SKSE::PluginDeclaration::GetSingleton();
    SKSEMenuFramework::SetSection(std::string(plugin->GetName()));

    SKSEMenuFramework::AddSectionItem("General", RenderGeneral);
    SKSEMenuFramework::AddSectionItem("Presets", RenderPresets);
    SKSEMenuFramework::AddSectionItem("Timers/Bleedout", RenderBleedout);
    SKSEMenuFramework::AddSectionItem("Timers/GetUp", RenderGetUp);
    SKSEMenuFramework::AddSectionItem("Timers/Flee", RenderFlee);
    SKSEMenuFramework::AddSectionItem("Timers/Cower", RenderCower);
    SKSEMenuFramework::AddSectionItem("Timers/Recover", RenderRecover);
    SKSEMenuFramework::AddSectionItem("Yield Chance", RenderYieldChance);
    SKSEMenuFramework::AddSectionItem("Misc", RenderMisc);
    SKSEMenuFramework::AddSectionItem("Exclusions", RenderExclusions);

    logger::info("Settings UI registered with SKSEMenuFramework.");
  }
}
