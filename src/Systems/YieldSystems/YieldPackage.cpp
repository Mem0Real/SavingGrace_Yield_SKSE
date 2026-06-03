#include "pch.h"

#include "Data/SharedData.h"
#include "Forms/FormLocator.h"

namespace SG::YieldData {

  using namespace SG::Shared;

  void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor || !from) {
      return;
    }

    actor->InitiateFlee(
      from,           // a_fleeRef: flee FROM player
      false,          // a_runOnce: false so they keep fleeing
      true,           // a_knows: they know about the threat
      false,          // a_combatMode: not while in combat
      nullptr,        // a_cell: auto-detect
      from,           // a_ref: auto-detect
      800.0f,         // a_fleeFromDist
      800.0f          // a_fleeToDist: flee far away
    );

    logger::info("Initiated Flee package for {}", actor->GetName());
  }
}
