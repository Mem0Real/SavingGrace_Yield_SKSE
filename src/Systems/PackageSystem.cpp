#include "pch.h"

#include "Systems/PackageSystem.h"

namespace SG::Systems::Package {
  void Start(RE::Actor* actor, RE::TESPackage* package) {
    if (!actor || !package) return;

    logger::info("Starting package injection");

    auto* process = actor->GetActorRuntimeData().currentProcess;
    if (!process) return;

    logger::info("Injecting via SetRunOncePackage");

    // process->SetRunOncePackage(package, actor);

    actor->PutCreatedPackage(package, false, false, false);

    actor->EvaluatePackage(true, true);
  }

  void Stop(RE::Actor* actor) {
    if (!actor) return;

    actor->EvaluatePackage();
  }
}
