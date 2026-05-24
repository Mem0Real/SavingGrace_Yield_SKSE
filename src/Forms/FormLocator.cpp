#include "pch.h"

#include "Forms/FormLocator.h"

#include "Forms/FormIDs.h"

namespace SG::Forms {
  namespace {
    RE::TESFaction* yieldFaction = nullptr;
    RE::TESFaction* lastStandFaction = nullptr;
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

    return yieldFaction && lastStandFaction;
  }

  RE::TESFaction* GetYieldFaction() {
    return yieldFaction;
  }

  RE::TESFaction* GetLastStandFaction() {
    return lastStandFaction;
  }
}
