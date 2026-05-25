#pragma once

namespace RE {
  class TESFaction;
  class TESPackage;
}

namespace SG::Forms {
  bool LoadForms();

  RE::TESFaction* GetYieldFaction();
  RE::TESFaction* GetLastStandFaction();

  RE::TESPackage* GetFleePackage();
  RE::TESPackage* GetCowerPackage();
}
