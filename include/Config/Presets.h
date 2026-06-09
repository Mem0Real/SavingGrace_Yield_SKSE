#pragma once

#include <cstdint>
#include <string>
#include <unordered_set>

namespace RE {
  class BGSKeyword;
  class TESFaction;
}

namespace SG::Config {

  enum class YieldChancePreset : std::uint8_t {
    Cowardly,
    Balanced,
    Strict,
    Realistic,
    Custom
  };

  enum class FleeDistancePreset : std::uint8_t {
    None,
    Short,
    Mid,
    Far,
    Custom
  };

  enum class CowerDurationPreset : std::uint8_t {
    Short,
    Mid,
    Long,
    Custom
  };

  enum class RecoveryDurationPreset : std::uint8_t {
    Short,
    Mid,
    Long,
    Custom
  };

  // ---- String conversion declarations ----
  const char* YieldChancePresetToString(YieldChancePreset p);
  YieldChancePreset StringToYieldChancePreset(const char* s);

  const char* FleeDistancePresetToString(FleeDistancePreset p);
  FleeDistancePreset StringToFleeDistancePreset(const char* s);

  const char* CowerDurationPresetToString(CowerDurationPreset p);
  CowerDurationPreset StringToCowerDurationPreset(const char* s);

  const char* RecoveryDurationPresetToString(RecoveryDurationPreset p);
  RecoveryDurationPreset StringToRecoveryDurationPreset(const char* s);

  // ---- FormID set serialization ----
  std::string FormIDSetToString(const std::unordered_set<RE::FormID>& set);
  void StringToFormIDSet(const char* s, std::unordered_set<RE::FormID>& out);
}
