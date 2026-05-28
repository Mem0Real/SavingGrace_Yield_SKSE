#pragma once

#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>

#include <REL/Relocation.h>
#include <spdlog/sinks/basic_file_sink.h>

#include <thread>
#include <chrono>

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_set>
#include <memory>
#include <optional>
#include <span>

#include "SimpleIni.h"

using namespace std::literals;

namespace logger = SKSE::log;

namespace stl {
  using namespace SKSE::stl;
  // write_vfunc: hooks a virtual function by vtable index
  // T = the RE class whose vtable I'm patching (e.g. RE::Actor)
  // F = the hook struct that has ::idx, ::func, ::Thunk

  template <class T, class F>
  void write_vfunc() {
    REL::Relocation<std::uintptr_t> vtbl{ T::VTABLE[0] };
    F::func = vtbl.write_vfunc(F::idx, F::Thunk);
  }

  template <class T>
  void write_thunk_call(std::uintptr_t a_src) {
    auto& trampoline = SKSE::GetTrampoline();
    T::func = trampoline.write_call<5>(a_src, T::Thunk);
  }

  template <class T>
  void write_thunk_branch(std::uintptr_t a_src) {
    auto& trampoline = SKSE::GetTrampoline();
    T::func = trampoline.write_branch<5>(a_src, T::Thunk);
  }
}
