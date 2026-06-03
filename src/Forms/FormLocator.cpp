#include "pch.h"

#include "Forms/FormLocator.h"

#include "Forms/FormIDs.h"

namespace SG::Forms {
  namespace {
    RE::TESFaction* yieldFaction = nullptr;
    RE::TESFaction* lastStandFaction = nullptr;

    RE::TESPackage* bleedoutPackage = nullptr;
    RE::TESPackage* fleePackage = nullptr;
    RE::TESPackage* fleeFarPackage = nullptr;
    RE::TESPackage* cowerPackage = nullptr;
    RE::TESPackage* recoverPackage = nullptr;
  }

  bool LoadForms() {
    auto* dataHandler = RE::TESDataHandler::GetSingleton();
    if (!dataHandler) return false;

    yieldFaction = dataHandler->LookupForm<RE::TESFaction>(
      IDs::YieldFaction,
      "SavingGrace_Yield_Framework.esp"
    );

    lastStandFaction = dataHandler->LookupForm<RE::TESFaction>(
      IDs::LastStandFaction,
      "SavingGrace_Yield_Framework.esp"
    );

    bleedoutPackage = dataHandler->LookupForm<RE::TESPackage>(
      IDs::BleedoutPackage,
      "SavingGrace_Yield_Framework.esp"
    );

    fleePackage = dataHandler->LookupForm<RE::TESPackage>(
      IDs::FleePackage,
      "SavingGrace_Yield_Framework.esp"
    );

    fleeFarPackage = dataHandler->LookupForm<RE::TESPackage>(
      IDs::FleeFarPackage,
      "SavingGrace_Yield_Framework.esp"
    );

    cowerPackage = dataHandler->LookupForm<RE::TESPackage>(
      IDs::CowerPackage,
      "SavingGrace_Yield_Framework.esp"
    );

    recoverPackage = dataHandler->LookupForm<RE::TESPackage>(
      IDs::RecoverPackage,
      "SavingGrace_Yield_Framework.esp"
    );

    if (!bleedoutPackage) logger::critical("Can\'t find bleedout package");
    if (!fleePackage) logger::critical("Can\'t find flee package");
    if (!fleeFarPackage) logger::critical("Can\'t find far flee package");
    if (!cowerPackage) logger::critical("Can\'t find cower package");
    if (!recoverPackage) logger::critical("Can\'t find recover package");

    return yieldFaction && lastStandFaction && fleePackage && cowerPackage;
  }

  RE::TESFaction* GetYieldFaction() { return yieldFaction; }
  RE::TESFaction* GetLastStandFaction() { return lastStandFaction; }
  RE::TESPackage* GetBleedoutPackage() { return bleedoutPackage; }
  RE::TESPackage* GetFleePackage() { return fleePackage; }
  RE::TESPackage* GetFleeFarPackage() { return fleeFarPackage; }
  RE::TESPackage* GetCowerPackage() { return cowerPackage; }
  RE::TESPackage* GetRecoverPackage() { return recoverPackage; }
}
