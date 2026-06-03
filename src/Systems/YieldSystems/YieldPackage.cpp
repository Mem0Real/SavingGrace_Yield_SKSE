#include "pch.h"

#include "Data/SharedData.h"
#include "Forms/FormLocator.h"

namespace SG::YieldData {

  using namespace SG::Shared;

  // void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {

  //   g_targetActor = actor;

  //   // Approach A [DIDN'T WORK! "Error creating package" shows up in the log]
  //   g_createdPackage = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFleeNotCombat);
  //   if (!g_createdPackage) {
  //     logger::error("Error creating package");
  //     return;
  //   }

  //   g_createdPackage->SetPackType(RE::PACKAGE_PROCEDURE_TYPE::kFleeNotCombat);
  //   // g_createdPackage->packData.packType.set(RE::PACKAGE_TYPE::kFleeNotCombat);

  //   g_createdPackage->packData.maxSpeed.set(RE::PACKAGE_DATA::PreferredSpeed::kRun);

  //   // g_targetActor->PutCreatedPackage(g_createdPackage, true, true, false);
  //   // g_targetActor->EvaluatePackage(true, true);

  //   // ____________________________________________________________________ //

  //   // Approach B:
  //   auto* process = g_targetActor->GetActorRuntimeData().currentProcess;
  //   if (!process) {
  //     logger::error("Failed to get process for {}", g_targetActor->GetName());
  //     return;
  //   }

  //   process->SetRunOncePackage(g_createdPackage, g_targetActor);
  //   g_targetActor->EvaluatePackage(true, true);
  // }

  void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor) {
      logger::error("Actor not found!");
      return;
    }

    g_targetActor = actor;

    g_createdPackage = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFleeNotCombat);
    if (!g_createdPackage) {
      logger::error("CreatePackage failed!");
      return;
    }

    auto* templatePackage = SG::Forms::GetFleeFarPackage();
    if (templatePackage && templatePackage->data && g_createdPackage->data)
      g_createdPackage->data->Copy(templatePackage->data, g_createdPackage);

    g_createdPackage->packData.maxSpeed.set(RE::PACKAGE_DATA::PreferredSpeed::kRun);

    if (g_createdPackage->packTarg)
      g_createdPackage->packTarg->target.handle = from->GetHandle();

    auto* process = actor->GetActorRuntimeData().currentProcess;
    if (process) {
      process->SetRunOncePackage(g_createdPackage, actor);
      actor->EvaluatePackage(true, true);
    }
  }
}
