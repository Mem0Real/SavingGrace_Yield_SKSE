#pragma once

namespace SG::Hooks {
  class ActivateText {
  public:
    static constexpr std::size_t idx = 0x4C;  // ID

    static bool __fastcall Thunk(
      RE::TESBoundObject* a_this,
      RE::TESObjectREFR* a_target,
      RE::BSString& a_dest
    );

    static inline REL::Relocation <decltype(Thunk)> func;

    static void Install();
  };
}
