#pragma once

#include <string>
#include <unordered_set>

namespace RE {
  class BGSKeyword;
  class TESFaction;
}

namespace SG::Config {
  struct Settings {
    static inline bool enableYield = true;
    static inline bool enableLastStand = true;

    static inline std::unordered_set<RE::FormID> excludedRaces;
    static inline std::unordered_set<RE::FormID> excludedFactions;
    static inline std::unordered_set<RE::FormID> excludedNPCs;
  }
}
