#include "pch.h"

#include <filesystem>

#include "UI/Menu.h"

#include "Config/Settings.h"
#include "Config/Presets.h"
#include "Config/IniParser.h"
#include "UI/SKSEMenuFramework.h"

namespace SG::UI {
  namespace {
    // Label Helpers
    const char* YieldChancePresetLabel(Config::YieldChancePreset preset) {
      switch (preset) {
        case Config::YieldChancePreset::Cowardly:
          return "Cowardly";

        case Config::YieldChancePreset::Balanced:
          return "Balanced";

        case Config::YieldChancePreset::Brave:
          return "Brave";

        case Config::YieldChancePreset::Custom:
          return "Custom";
      }

      return "Balanced";
    }

    const char* YieldDurationPresetLabel(Config::YieldDurationPreset preset) {
      switch (preset) {
        case Config::YieldDurationPreset::Short:
          return "Short";

        case Config::YieldDurationPreset::Medium:
          return "Medium";

        case Config::YieldDurationPreset::Long:
          return "Long";

        case Config::YieldDurationPreset::Custom:
          return "Custom";
      }

      return "Medium";
    }

    float GameDaysToSeconds(float days) { return days * 360.0f; }
    float SecondsToGameDays(float sec)  { return sec / 360.0f; }

    // Readable muted text for info labels (brighter than TextDisabled)
    static const auto INFO_COLOR = ImGuiMCP::ImVec4(0.60f, 0.60f, 0.60f, 0.70f);

    void TextInfo(const char* fmt, ...) {
      va_list args;
      va_start(args, fmt);

      ImGuiMCP::PushStyleColor(ImGuiMCP::ImGuiCol_Text, INFO_COLOR);
      ImGuiMCP::TextV(fmt, args);
      ImGuiMCP::PopStyleColor();

      va_end(args);
    }

    void TextInfoWrapped(const char* fmt, ...) {
      va_list args;
      va_start(args, fmt);

      ImGuiMCP::PushStyleColor(ImGuiMCP::ImGuiCol_Text, INFO_COLOR);
      ImGuiMCP::TextWrappedV(fmt, args);
      ImGuiMCP::PopStyleColor();

      va_end(args);
    }

    // Auto-Save Helper Wrappers
    bool CheckboxSave(const char* label, bool* v) {
      if (ImGuiMCP::Checkbox(label, v)) {
        Config::IniParser::Save();
        return true;
      }
      return false;
    }

    bool DragFloatSave(const char* label, float* v, float speed, float min, float max, const char* format) {
      if (ImGuiMCP::DragFloat(label, v, speed, min, max, format)) {
        Config::IniParser::Save();
        return true;
      }
      return false;
    }

    bool DragIntSave(const char* label, int* v, float speed, int min, int max, const char* format = "%d") {
      if (ImGuiMCP::DragInt(label, v, speed, min, max, format)) {
        Config::IniParser::Save();
        return true;
      }
      return false;
    }

    bool TimerDragSave(const char* label, float& field, float speed, float minSec, float maxSec, const char* fmt) {
      float value = GameDaysToSeconds(field);
      if (ImGuiMCP::DragFloat(label, &value, speed, minSec, maxSec, fmt)) {
        field = SecondsToGameDays(std::max(value, minSec));
        Config::IniParser::Save();
        return true;
      }
      return false;
    }

    // Compact width for input boxes (~5 characters)
    float CompactItemWidth() { return ImGuiMCP::GetFontSize() * 2.0f; }

    // Main Tab
    void __stdcall RenderMain() {
      auto& settings = Config::Settings::Get();

      CheckboxSave("Mod Active", &settings.modEnabled);
      ImGuiMCP::NewLine();

      ImGuiMCP::SeparatorText("Presets");

      // Yield Chance Preset
      {
        int current = static_cast<int>(settings.yieldChancePreset);
        const char* items[] = {
          YieldChancePresetLabel(Config::YieldChancePreset::Cowardly),
          YieldChancePresetLabel(Config::YieldChancePreset::Balanced),
          YieldChancePresetLabel(Config::YieldChancePreset::Brave),
          YieldChancePresetLabel(Config::YieldChancePreset::Custom)
        };

        ImGuiMCP::BeginChild("YCGroup", ImGuiMCP::ImVec2(0, 0),
          ImGuiMCP::ImGuiChildFlags_Border | ImGuiMCP::ImGuiChildFlags_AutoResizeY);
        ImGuiMCP::Text("Yield Chance");

        for (uint8_t i = 0; i < std::size(items); i++) {
          if (ImGuiMCP::RadioButton(items[i], &current, i)) {
            settings.yieldChancePreset = static_cast<Config::YieldChancePreset>(current);
            settings.ApplyYieldChancePresetValues();
            Config::IniParser::Save();
          }
          if (i != std::size(items) - 1)
            ImGuiMCP::SameLine();
        }

        ImGuiMCP::NewLine();

        auto config = settings.GetYieldChanceConfig();
        TextInfo("Health: %.0f%%  |  Level: %.1fx  |  Allies: %d  |  Luck: %.2f",
          config.healthThreshold * 100.0f, config.levelRatio, config.allyCount, config.luckFactor);

        ImGuiMCP::EndChild();
      }

      // Yield Duration Preset
      {
        int current = static_cast<int>(settings.yieldDurationPreset);
        const char* items[] = {
          YieldDurationPresetLabel(Config::YieldDurationPreset::Short),
          YieldDurationPresetLabel(Config::YieldDurationPreset::Medium),
          YieldDurationPresetLabel(Config::YieldDurationPreset::Long),
          YieldDurationPresetLabel(Config::YieldDurationPreset::Custom)
        };

        ImGuiMCP::BeginChild("YDGroup", ImGuiMCP::ImVec2(0, 0),
          ImGuiMCP::ImGuiChildFlags_Border | ImGuiMCP::ImGuiChildFlags_AutoResizeY);
        ImGuiMCP::Text("Yield Duration");

        for (uint8_t i = 0; i < std::size(items); i++) {
          if (ImGuiMCP::RadioButton(items[i], &current, i)) {
            settings.yieldDurationPreset = static_cast<Config::YieldDurationPreset>(current);
            settings.ApplyYieldDurationPresetValues();
            Config::IniParser::Save();
          }
          if (i != std::size(items) - 1)
            ImGuiMCP::SameLine();
        }

        ImGuiMCP::NewLine();

        TextInfo("Bleedout: %.1fs  |  Flee: %.1fs - %.1fs  |  Cower: %.1fs  |  Recover: %.1fs",
          GameDaysToSeconds(settings.GetBleedoutDuration()),
          GameDaysToSeconds(settings.GetMinFleeDuration()),
          GameDaysToSeconds(settings.GetMaxFleeDuration()),
          GameDaysToSeconds(settings.GetCowerDuration()),
          GameDaysToSeconds(settings.GetRecoverDuration()));

        TextInfo("Flee Dist: %.0f  |  Recover Dist: %.0f",
          settings.GetFleeDistance(), settings.GetRecoverDistance());
        ImGuiMCP::EndChild();
      }

      ImGuiMCP::NewLine();
      if (ImGuiMCP::Button("Reset All to Defaults")) {
        settings.ResetAll();
        Config::IniParser::Save();
      }
    }

    // Customize Tab (Merge of YieldChance + Timers + Distances + Exclusions)

    void __stdcall RenderCustomize() {
      auto& settings = Config::Settings::Get();
      bool isCustomYC = settings.yieldChancePreset == Config::YieldChancePreset::Custom;
      bool isCustomDur = settings.yieldDurationPreset == Config::YieldDurationPreset::Custom;

      // Exclusions
      ImGuiMCP::SeparatorText("Exclusion Filters");
      if (ImGuiMCP::BeginTable("CustExcl", 2, ImGuiMCP::ImGuiTableFlags_SizingStretchSame)) {
        ImGuiMCP::TableNextColumn();
        CheckboxSave("Exclude Essential", &settings.excludeEssential);

        ImGuiMCP::TableNextColumn();
        CheckboxSave("Exclude Protected", &settings.excludeProtected);

        ImGuiMCP::TableNextColumn();
        CheckboxSave("Exclude Summoned", &settings.excludeSummoned);

        ImGuiMCP::TableNextColumn();
        CheckboxSave("Exclude Children", &settings.excludeChildren);

        ImGuiMCP::TableNextColumn();
        CheckboxSave("Exclude Animals", &settings.excludeAnimals);

        ImGuiMCP::NewLine();

        ImGuiMCP::SeparatorText("Form ID Exclusions");
        TextInfo("Edit these via the INI file.");

        ImGuiMCP::Indent(15.0f);
        TextInfoWrapped("Races: %zu entries", settings.excludedRaces.size());
        TextInfoWrapped("Factions: %zu entries", settings.excludedFactions.size());
        TextInfoWrapped("NPCs: %zu entries", settings.excludedNPCs.size());
        ImGuiMCP::Unindent(15.0f);

        ImGuiMCP::EndTable();
      }

      // Yield Chance
      ImGuiMCP::SeparatorText("Yield Chance");
      if (!isCustomYC) {
        ImGuiMCP::SameLine();
        if(ImGuiMCP::Button("Customize"))
          settings.yieldChancePreset = Config::YieldChancePreset::Custom;
      }

      if (ImGuiMCP::BeginTable("CustYC", 2, ImGuiMCP::ImGuiTableFlags_SizingStretchSame)) {
        if (!isCustomYC) {
          auto config = settings.GetYieldChanceConfig();

          ImGuiMCP::TableNextColumn();
          TextInfo("Health Threshold: %.0f%%", config.healthThreshold * 100.0f);

          ImGuiMCP::TableNextColumn();
          TextInfo("Level Ratio: %.1fx", config.levelRatio);

          ImGuiMCP::TableNextColumn();
          TextInfo("Nearby Allies: %d", config.allyCount);

          ImGuiMCP::TableNextColumn();
          TextInfo("Luck Factor: %.2f", config.luckFactor);
        } else {
          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          DragFloatSave("Health Threshold", &settings.healthThreshold, 0.01f, 0.01f, 1.0f, "%.2f");

          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          DragFloatSave("Level Ratio", &settings.levelRatio, 0.1f, 0.1f, 5.0f, "%.1f");

          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          DragIntSave("Nearby Allies", &settings.allyCount, 0.5f, 0, 10);

          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          DragFloatSave("Luck Factor", &settings.luckFactor, 0.05f, 0.0f, 1.0f, "%.2f");
        }

        ImGuiMCP::EndTable();
      }

      // Timers
      ImGuiMCP::SeparatorText("Timers");
      if (!isCustomDur) {
        ImGuiMCP::SameLine();
        if(ImGuiMCP::Button("Customize"))
          settings.yieldDurationPreset = Config::YieldDurationPreset::Custom;
      }

      if (ImGuiMCP::BeginTable("CustTimers", 2, ImGuiMCP::ImGuiTableFlags_SizingStretchSame)) {
        if (!isCustomDur) {
          ImGuiMCP::TableNextColumn();
          TextInfo("Bleedout: %.1fs", GameDaysToSeconds(settings.GetBleedoutDuration()));

          ImGuiMCP::TableNextColumn();
          TextInfo("Min Flee: %.1fs", GameDaysToSeconds(settings.GetMinFleeDuration()));

          ImGuiMCP::TableNextColumn();
          TextInfo("Max Flee: %.1fs", GameDaysToSeconds(settings.GetMaxFleeDuration()));

          ImGuiMCP::TableNextColumn();
          TextInfo("Cower: %.1fs",    GameDaysToSeconds(settings.GetCowerDuration()));

          ImGuiMCP::TableNextColumn();
          TextInfo("Recover: %.1fs",  GameDaysToSeconds(settings.GetRecoverDuration()));

          ImGuiMCP::TableNextColumn();
          TextInfo("GetUp: %.1fs",    GameDaysToSeconds(settings.getUpDuration));
        } else {
          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          TimerDragSave("Bleedout (s)", settings.bleedoutDuration, 0.5f, 1.0f, 60.0f, "%.1f");

          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          TimerDragSave("Min Flee (s)", settings.minFleeDuration, 0.5f, 1.0f, 60.0f, "%.1f");

          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          TimerDragSave("Max Flee (s)", settings.maxFleeDuration, 0.5f, 1.0f, 120.0f, "%.1f");

          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          TimerDragSave("Cower (s)",    settings.cowerDuration, 1.0f, 5.0f, 300.0f, "%.1f");

          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          TimerDragSave("Recover (s)",  settings.recoverDuration, 1.0f, 10.0f, 600.0f, "%.1f");

          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          TimerDragSave("GetUp (s)",    settings.getUpDuration, 0.25f, 0.5f, 30.0f, "%.1f");
        }
        ImGuiMCP::EndTable();
      }

      // Distances
      ImGuiMCP::SeparatorText("Distances");
      if (!isCustomDur) {
        ImGuiMCP::SameLine();
        if(ImGuiMCP::Button("Customize"))
          settings.yieldDurationPreset = Config::YieldDurationPreset::Custom;
      }

      if (ImGuiMCP::BeginTable("CustDists", 2, ImGuiMCP::ImGuiTableFlags_SizingStretchSame)) {
        if (!isCustomDur) {
          ImGuiMCP::TableNextColumn();
          TextInfo("Flee Distance: %.0f", settings.GetFleeDistance());
          ImGuiMCP::TableNextColumn();
          TextInfo("Recover Distance: %.0f", settings.GetRecoverDistance());
        } else {
          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          DragFloatSave("Flee Distance", &settings.fleeDistance, 50.0f, 100.0f, 50000.0f, "%.0f");
          ImGuiMCP::TableNextColumn();
          ImGuiMCP::SetNextItemWidth(CompactItemWidth());
          DragFloatSave("Recover Distance", &settings.recoverDistance, 50.0f, 100.0f, 50000.0f, "%.0f");
        }
        ImGuiMCP::EndTable();
      }
    }

    // Advanced Tab (merged Advanced + Misc, minus what's in Customize)

    void __stdcall RenderAdvanced() {
      auto& settings = Config::Settings::Get();

      // Behavior
      ImGuiMCP::SeparatorText("Behavior");
      if (ImGuiMCP::BeginTable("AdvBehavior", 2, ImGuiMCP::ImGuiTableFlags_SizingStretchSame)) {
        ImGuiMCP::TableNextColumn();
        CheckboxSave("Enable Last Stand", &settings.enableLastStand);

        ImGuiMCP::NewLine();
        ImGuiMCP::TableNextColumn();
        ImGuiMCP::Text("");

        ImGuiMCP::TableNextColumn();
        ImGuiMCP::SetNextItemWidth(CompactItemWidth());
        DragIntSave("Min Hits Before Bleedout", &settings.minHitsBeforeBleedout, 0.5f, 1, 20);

        ImGuiMCP::TableNextColumn();
        ImGuiMCP::SetNextItemWidth(CompactItemWidth());
        DragIntSave("Max Hits Before Last Stand", &settings.maxPostYieldHitsBeforeLastStand, 0.5f, 1, 20);

        ImGuiMCP::EndTable();
      }

      // Delays
      ImGuiMCP::SeparatorText("Delays");
      if (ImGuiMCP::BeginTable("AdvDelays", 2, ImGuiMCP::ImGuiTableFlags_SizingStretchSame)) {
        ImGuiMCP::TableNextColumn();
        ImGuiMCP::SetNextItemWidth(CompactItemWidth());
        TimerDragSave("High-Five Delay (s)", settings.highFiveDelay, 0.1f, 0.0f, 30.0f, "%.1f");
        ImGuiMCP::TableNextColumn();
        ImGuiMCP::SetNextItemWidth(CompactItemWidth());
        TimerDragSave("Flush Combat Delay (s)", settings.flushCombatDelay, 0.1f, 0.5f, 30.0f, "%.1f");
        ImGuiMCP::TableNextColumn();
        ImGuiMCP::SetNextItemWidth(CompactItemWidth());
        TimerDragSave("Cower Delay (s)", settings.cowerDelay, 0.1f, 0.0f, 30.0f, "%.1f");
        ImGuiMCP::EndTable();
      }

      // Advanced Distances
      ImGuiMCP::SeparatorText("Advanced Distances");
      if (ImGuiMCP::BeginTable("AdvDists", 2, ImGuiMCP::ImGuiTableFlags_SizingStretchSame)) {
        ImGuiMCP::TableNextColumn();
        ImGuiMCP::SetNextItemWidth(CompactItemWidth());
        DragFloatSave("Safe Distance", &settings.safeDistance, 10.0f, 0.0f, 5000.0f, "%.0f");
        ImGuiMCP::TableNextColumn();
        ImGuiMCP::SetNextItemWidth(CompactItemWidth());
        DragFloatSave("Abandon Distance", &settings.abandonDistance, 10.0f, 0.0f, 5000.0f, "%.0f");
        ImGuiMCP::EndTable();
      }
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

    SKSEMenuFramework::AddSectionItem("Main", RenderMain);
    SKSEMenuFramework::AddSectionItem("Customize", RenderCustomize);
    SKSEMenuFramework::AddSectionItem("Advanced", RenderAdvanced);

    logger::info("Settings UI registered with SKSEMenuFramework.");
  }
}
