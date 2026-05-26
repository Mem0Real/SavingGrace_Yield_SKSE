#include "pch.h"

#include "Systems/PackageSystem.h"

namespace SG::Systems::Package {
  void Apply(RE::Actor* actor, RE::TESPackage* package) {
    if (!actor || !package) return;

    logger::info("Starting package injection");

    actor->StopInteractingQuick(true);
    actor->EvaluatePackage();
    actor->PutCreatedPackage(package, false, false, false);
    actor->EvaluatePackage();
  }

  void Stop(RE::Actor* actor) {
    if (!actor) return;

    actor->EvaluatePackage();
  }
}
