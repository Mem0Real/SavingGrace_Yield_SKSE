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
#include "MinHook.h"

using namespace std::literals;

namespace logger = SKSE::log;

namespace stl {
  using namespace SKSE::stl;
  // write_vfunc: hooks a virtual function by vtable index
  // T = the RE class whose vtable I'm patching (e.g. RE::Actor)
  // F = the hook struct that has ::idx, ::func, ::Thunk
  // idx = directly give the index along with the variant ID

  template <class T, class F>
  void write_vfunc() {
    REL::Relocation<std::uintptr_t> vtbl{ T::VTABLE[0] };
    F::func = vtbl.write_vfunc(F::idx, F::Thunk);
  }

  template <class T, std::size_t idx, class F>
  void write_vfunc() {
    REL::Relocation<std::uintptr_t> vtbl{ T::VTABLE[0] };
    F::func = vtbl.write_vfunc(idx, F::Thunk);
  }

  template <std::size_t idx, class F>
  void write_vfunc(REL::VariantID id) {
    REL::Relocation<std::uintptr_t> vtbl{ id };
    F::func = vtbl.write_vfunc(idx, F::Thunk);
  }

  template <class T>
  void write_thunk_call(std::uintptr_t a_address) {
    auto& trampoline = SKSE::GetTrampoline();
    T::func = trampoline.write_call<5>(a_address, T::Thunk);
  }
}
