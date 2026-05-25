#include "pch.h"

#include "Forms/FormLocator.h"

#include "Forms/FormIDs.h"

namespace SG::Forms {
  namespace {
    RE::TESFaction* yieldFaction = nullptr;
    RE::TESFaction* lastStandFaction = nullptr;

    RE::TESPackage* fleePackage = nullptr;
    RE::TESPackage* cowerPackage = nullptr;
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

    fleePackage = dataHandler->LookupForm<RE::TESPackage>(
      IDs::FleePackage,
      "SavingGrace_Yield_Framework.esp"
    );

    cowerPackage = dataHandler->LookupForm<RE::TESPackage>(
      IDs::CowerPackage,
      "SavingGrace_Yield_Framework.esp"
    );

    if (!fleePackage) logger::critical("Can\'t find flee package");
    if (!cowerPackage) logger::critical("Can\'t find cower package");

    return yieldFaction && lastStandFaction && fleePackage && cowerPackage;
  }

  RE::TESFaction* GetYieldFaction() {
    return yieldFaction;
  }

  RE::TESFaction* GetLastStandFaction() {
    return lastStandFaction;
  }

  RE::TESPackage* GetFleePackage() {
      return fleePackage;
  }

  RE::TESPackage* GetCowerPackage() {
      return cowerPackage;
  }
}
