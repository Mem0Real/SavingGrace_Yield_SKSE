#pragma once

namespace RE {
  class Actor;
}

namespace SG::Hooks {

  class Package{
    public:
      using PackageFunc = __int64(__fastcall*)(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        RE::Actor* a_actor
      );

      static inline PackageFunc g_original = nullptr;

      static __int64 __fastcall Hook_Package(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        RE::Actor* a_actor
      );

      static void Install();
  };
}
