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

      case YieldChancePreset::Strict:
        return "Strict";

      case YieldChancePreset::Realistic:
        return "Realistic";

      case YieldChancePreset::Custom:
        return "Custom";

    }
    return "Balanced";
  }

  YieldChancePreset StringToYieldChancePreset(const char* s) {
    if (strcmp(s, "Cowardly") == 0)
      return YieldChancePreset::Cowardly;

    if (strcmp(s, "Strict") == 0)
      return YieldChancePreset::Strict;

    if (strcmp(s, "Realistic") == 0)
      return YieldChancePreset::Realistic;

    if (strcmp(s, "Custom") == 0)
      return YieldChancePreset::Custom;

    return YieldChancePreset::Balanced;
  }

  const char* FleeDistancePresetToString(FleeDistancePreset p) {
    switch (p) {
      case FleeDistancePreset::None:
        return "None";

      case FleeDistancePreset::Short:
        return "Short";

      case FleeDistancePreset::Mid:
        return "Mid";

      case FleeDistancePreset::Far:
        return "Far";

      case FleeDistancePreset::Custom:
        return "Custom";

    }
    return "Mid";
  }

  FleeDistancePreset StringToFleeDistancePreset(const char* s) {
    if (strcmp(s, "None") == 0)
      return FleeDistancePreset::None;

    if (strcmp(s, "Short") == 0)
      return FleeDistancePreset::Short;

    if (strcmp(s, "Far") == 0)
      return FleeDistancePreset::Far;

    if (strcmp(s, "Custom") == 0)
      return FleeDistancePreset::Custom;

    return FleeDistancePreset::Mid;
  }

  const char* CowerDurationPresetToString(CowerDurationPreset p) {
    switch (p) {
      case CowerDurationPreset::Short:
        return "Short";

      case CowerDurationPreset::Mid:
        return "Mid";

      case CowerDurationPreset::Long:
        return "Long";

      case CowerDurationPreset::Custom:
        return "Custom";
    }

    return "Mid";
  }

  CowerDurationPreset StringToCowerDurationPreset(const char* s) {
    if (strcmp(s, "Short") == 0)
        return CowerDurationPreset::Short;

    if (strcmp(s, "Long") == 0)
        return CowerDurationPreset::Long;

    if (strcmp(s, "Custom") == 0)
      return CowerDurationPreset::Custom;

    return CowerDurationPreset::Mid;
  }

  const char* RecoveryDurationPresetToString(RecoveryDurationPreset p) {
    switch (p) {
      case RecoveryDurationPreset::Short:
        return "Short";

      case RecoveryDurationPreset::Mid:
        return "Mid";

      case RecoveryDurationPreset::Long:
        return "Long";

      case RecoveryDurationPreset::Custom:
        return "Custom";
    }

    return "Mid";
  }

  RecoveryDurationPreset StringToRecoveryDurationPreset(const char* s) {
    if (strcmp(s, "Short") == 0)
      return RecoveryDurationPreset::Short;

    if (strcmp(s, "Long") == 0)
      return RecoveryDurationPreset::Long;

    if (strcmp(s, "Custom") == 0)
      return RecoveryDurationPreset::Custom;

    return RecoveryDurationPreset::Mid;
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
