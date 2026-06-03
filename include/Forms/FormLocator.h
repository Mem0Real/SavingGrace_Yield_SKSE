#pragma once

namespace RE {
  class TESFaction;
  class TESPackage;
}

namespace SG::Forms {
  bool LoadForms();

  RE::TESFaction* GetYieldFaction();
  RE::TESFaction* GetLastStandFaction();

  RE::TESPackage* GetBleedoutPackage();
  RE::TESPackage* GetFleePackage();
  RE::TESPackage* GetFleeFarPackage();
  RE::TESPackage* GetCowerPackage();
  RE::TESPackage* GetRecoverPackage();
}
