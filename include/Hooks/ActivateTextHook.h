#pragma once

namespace SG::Hooks {
  class ActivateTextHook {
  public:
    static constexpr std::size_t idx = 0x4C;

    static bool Thunk(RE::TESBoundObject* a_this, RE::TESObjectREFR* a_target, RE::BSString& a_dest);
    static void Install();

    static inline REL::Relocation <decltype(Thunk)> func;
  };
}
