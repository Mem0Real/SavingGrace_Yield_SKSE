#include "pch.h"
#include "Config/Presets.h"

#include <cstring>
#include <cstdio>
#include <sstream>

namespace SG::Config {

  const char* YieldChancePresetToString(YieldChancePreset p) {
    switch (p) {
      case YieldChancePreset::Cowardly:
        return "Cowardly";

      case YieldChancePreset::Balanced:
        return "Balanced";

      case YieldChancePreset::Brave:
        return "Brave";

      case YieldChancePreset::Custom:
        return "Custom";
    }

    return "Balanced";
  }

  YieldChancePreset StringToYieldChancePreset(const char* s) {
    if (strcmp(s, "Cowardly") == 0)
      return YieldChancePreset::Cowardly;

    if (strcmp(s, "Brave") == 0)
      return YieldChancePreset::Brave;

    if (strcmp(s, "Custom") == 0)
      return YieldChancePreset::Custom;

    return YieldChancePreset::Balanced;
  }

  const char* YieldDurationPresetToString(YieldDurationPreset p) {
    switch (p) {
      case YieldDurationPreset::Short:
        return "Short";

      case YieldDurationPreset::Medium:
        return "Medium";

      case YieldDurationPreset::Long:
        return "Long";

      case YieldDurationPreset::Custom:
        return "Custom";
    }
    return "Medium";
  }

  YieldDurationPreset StringToYieldDurationPreset(const char* s) {
    if (strcmp(s, "Short") == 0)
      return YieldDurationPreset::Short;

    if (strcmp(s, "Long") == 0)
      return YieldDurationPreset::Long;

    if (strcmp(s, "Custom") == 0)
      return YieldDurationPreset::Custom;

    return YieldDurationPreset::Medium;
  }

  std::string FormIDSetToString(const std::unordered_set<RE::FormID>& set) {
    std::string result;

    for (auto id : set) {
      if (!result.empty()) result += ',';
      char buf[9];
      snprintf(buf, sizeof(buf), "%08X", id);
      result += buf;
    }

    return result;
  }

  void StringToFormIDSet(const char* s, std::unordered_set<RE::FormID>& out) {
    out.clear();
    if (!s || !*s) return;

    std::istringstream stream(s);
    std::string token;

    while (std::getline(stream, token, ',')) {
      RE::FormID id;
      if (sscanf_s(token.c_str(), "%X", &id) == 1)
        out.insert(id);
    }
  }
}
