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
    Brave,
    Custom
  };

  /// Controls all timers & distances as a single bundle.
  enum class YieldDurationPreset : std::uint8_t {
    Short,
    Medium,
    Long,
    Custom
  };

  // String conversion declarations
  const char* YieldChancePresetToString(YieldChancePreset preset);
  YieldChancePreset StringToYieldChancePreset(const char* string);

  const char* YieldDurationPresetToString(YieldDurationPreset preset);
  YieldDurationPreset StringToYieldDurationPreset(const char* string);

  // FormID set serialization
  std::string FormIDSetToString(const std::unordered_set<RE::FormID>& set);
  void StringToFormIDSet(const char* s, std::unordered_set<RE::FormID>& out);
}
