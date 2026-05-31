#pragma once

namespace RE {
    class Actor;
    class BGSRefAlias;
}

namespace SG::Systems::Alias {
  bool Initialize();
  bool Assign(RE::Actor* actor);
  void Release(RE::Actor* actor);
  void Restore();
  void Reset();

  RE::BGSRefAlias* GetAlias(uint32_t index);
}
