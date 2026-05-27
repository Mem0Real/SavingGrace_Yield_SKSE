#pragma once

#include "REL/Relocation.h"

namespace stl {
  template <class T, class F>

  void write_vfunc() {
    REL::Relocation<std::uintptr_t> vtbl{T::VTABLE[0]};

    F::func = vtbl.write_vfunc(F::idx, F::Thunk);
  }
}
