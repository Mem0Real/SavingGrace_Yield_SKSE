#pragma once

namespace RE {
  class TESFaction;
}

namespace SG::Forms {
  bool LoadForms();

  RE::TESFaction* GetYieldFaction();
  RE::TESFaction* GetLastStandFaction();
}
