#include "pch.h"

#include "Data/SharedData.h"
#include "Forms/FormLocator.h"

namespace SG::YieldData {

  using namespace SG::Shared;

  /* ---------------TRYING TO CREATE A PACKAGE FROM SCRATCH ------------- */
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

  /* ----------- TYING TO COPY EXISTING PACKAGE ------------ */
  // void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
  //   if (!actor) {
  //     logger::error("Actor not found!");
  //     return;
  //   }

  //   g_targetActor = actor;

  //   g_createdPackage = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFleeNotCombat);
  //   if (!g_createdPackage) {
  //     logger::error("CreatePackage failed!");
  //     return;
  //   }

  //   auto* templatePackage = SG::Forms::GetFleeFarPackage();
  //   if (templatePackage && templatePackage->data && g_createdPackage->data)
  //     g_createdPackage->data->Copy(templatePackage->data, g_createdPackage);

  //   g_createdPackage->packData.maxSpeed.set(RE::PACKAGE_DATA::PreferredSpeed::kRun);

  //   if (g_createdPackage->packTarg)
  //     g_createdPackage->packTarg->target.handle = from->GetHandle();

  //   auto* process = actor->GetActorRuntimeData().currentProcess;
  //   if (process) {
  //     process->SetRunOncePackage(g_createdPackage, actor);
  //     actor->EvaluatePackage(true, true);
  //   }
  // }

  /* -------------- TRYING DYNAMIC TARGET ON ESP PACKAGE--------------- */
  // void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
  //   g_targetActor = actor;

  //   g_createdPackage = SG::Forms::GetFleeFarPackage();  // ESP package
  //   if (!g_targetActor) return;

  //   // Override its target to the aggressor (the player)
  //   if (g_createdPackage->packTarg) {
  //     g_createdPackage->packTarg->targType = 0;                       // 0 = specific reference
  //     g_createdPackage->packTarg->target.handle = from->GetHandle();  // dynamic!
  //   }

  //   auto* process = g_targetActor->GetActorRuntimeData().currentProcess;
  //   if (process) {
  //     process->SetRunOncePackage(g_createdPackage, g_targetActor);
  //     g_targetActor->EvaluatePackage(true, true);
  //   }
  // }

  /* ------ TRYING TO MANUALLY CONSTRUCT packTarg ON RUNTIME PACKAGE ------ */
  // void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
  //   g_createdPackage = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFleeNotCombat);
  //   if (!g_createdPackage) return;

  //   // Copy data entries from ESP template (one-time dependency)
  //   auto* templatePkg = SG::Forms::GetFleeFarPackage();
  //   if (templatePkg && templatePkg->data && g_createdPackage->data)
  //     g_createdPackage->data->Copy(templatePkg->data, g_createdPackage);

  //   // Create a new PackageTarget pointing to the player
  //   auto* targ = new RE::PackageTarget();
  //   targ->targType = 0;                        // specific reference
  //   targ->target.handle = from->GetHandle();    // player's handle
  //   targ->value = 0;                            // unused for flee
  //   g_createdPackage->packTarg = targ;

  //   // Set packLoc to location near the player (for the 'flee to' part)
  //   // pkg->packLoc would need a similar treatment — this is the harder part

  //   g_createdPackage->packData.maxSpeed.set(RE::PACKAGE_DATA::PreferredSpeed::kRun);

  //   auto* process = g_targetActor->GetActorRuntimeData().currentProcess;
  //   if (process) {
  //     process->SetRunOncePackage(g_createdPackage, g_targetActor);
  //     g_targetActor->EvaluatePackage(true, true);
  //   }
  // }

  /* -------------- ALLOCATE VIA GAME HEAP --------------- */
  // void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
  //   // 1. Create skeleton
  //   g_createdPackage = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFleeNotCombat);
  //   if (!g_createdPackage) { logger::error("CreatePackage failed"); return; }

  //   // 2. Copy IPackageData entries from the ESP template (provisional)
  //   auto* templatePkg = SG::Forms::GetFleeFarPackage();
  //   if (templatePkg && templatePkg->data && g_createdPackage->data)
  //     g_createdPackage->data->Copy(templatePkg->data, g_createdPackage);

  //   // 3. Allocate a PackageTarget through the GAME HEAP (not 'new')
  //   auto* targ = RE::malloc<RE::PackageTarget>();
  //   std::memset(targ, 0, sizeof(RE::PackageTarget));
  //   targ->targType = 0;                        // 0 = specific reference
  //   targ->target.handle = from->GetHandle();    // player handle
  //   g_createdPackage->packTarg = targ;

  //   // 4. Clone packLoc from the template (has vtable, can't construct ourselves)
  //   if (templatePkg && templatePkg->packLoc) {
  //     auto* locMem = RE::malloc(sizeof(RE::PackageLocation));
  //     std::memcpy(locMem, templatePkg->packLoc, sizeof(RE::PackageLocation));
  //     // Fix up the loc to point to the player
  //     auto* loc = static_cast<RE::PackageLocation*>(locMem);
  //     loc->locType = RE::PackageLocation::Type::kNearReference;
  //     loc->data.refHandle = from->GetHandle();
  //     loc->rad = 800;
  //     g_createdPackage->packLoc = loc;
  //   }

  //   // 5. Speed and flags
  //   g_createdPackage->packData.maxSpeed.set(RE::PACKAGE_DATA::PreferredSpeed::kRun);

  //   // 6. Apply
  //   auto* process = g_targetActor->GetActorRuntimeData().currentProcess;
  //   if (process) {
  //     process->SetRunOncePackage(g_createdPackage, g_targetActor);
  //     g_targetActor->EvaluatePackage(true, true);
  //   }
  // }

  /* -----------Same as above but no deps ---------------- */
  // void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
  //   g_createdPackage = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFleeNotCombat);
  //   if (!g_createdPackage) return;

  //   auto* templatePkg = Forms::GetFleePackage();

  //   if (templatePkg && templatePkg->data && g_createdPackage->data)
  //     g_createdPackage->data->Copy(templatePkg->data, g_createdPackage);

  //   // Only set packTarg — skip packLoc for now
  //   auto* targ = RE::malloc<RE::PackageTarget>();
  //   std::memset(targ, 0, sizeof(RE::PackageTarget));
  //   targ->targType = 0;
  //   targ->target.handle = from->GetHandle();
  //   g_createdPackage->packTarg = targ;

  //   g_createdPackage->packData.maxSpeed.set(RE::PACKAGE_DATA::PreferredSpeed::kRun);

  //   auto* process = g_targetActor->GetActorRuntimeData().currentProcess;
  //   if (process) {
  //     process->SetRunOncePackage(g_createdPackage, g_targetActor);
  //     g_targetActor->EvaluatePackage(true, true);
  //   }
  // }


  /* Final Verdict.. We need the ESP after all! */
  void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor) return;

    g_targetActor = actor;
    g_createdPackage = SG::Forms::GetFleeFarPackage();   // From ESP

    if (g_createdPackage->packTarg)
      g_createdPackage->packTarg->target.handle = from->GetHandle();  // Dynamic target

    auto* process = actor->GetActorRuntimeData().currentProcess;
    if (process) {
      process->SetRunOncePackage(g_createdPackage, actor);
      actor->EvaluatePackage(true, true);
    }
  }
}
