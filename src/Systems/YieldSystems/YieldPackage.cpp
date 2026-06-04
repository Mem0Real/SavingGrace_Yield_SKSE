#include "pch.h"

#include "Data/SharedData.h"
#include "Forms/FormLocator.h"
#include "Systems/YieldPackage.h"

namespace SG::YieldPackage {

  using namespace SG::Shared;

  void InjectFleePackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor) return;

    g_targetActor = actor;
    g_createdPackage = SG::Forms::GetFleePackage();   // From ESP

    if (g_createdPackage->packTarg)
      g_createdPackage->packTarg->target.handle = from->GetHandle();  // Dynamic target

    auto* process = actor->GetActorRuntimeData().currentProcess;
    if (process)
      process->SetRunOncePackage(g_createdPackage, actor);
  }

  void InjectCowerPackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor) return;

    g_targetActor = actor;
    g_createdPackage = SG::Forms::GetCowerPackage();   // From ESP

    if (g_createdPackage->packTarg)
      g_createdPackage->packTarg->target.handle = from->GetHandle();  // Dynamic target

    auto* process = actor->GetActorRuntimeData().currentProcess;
    if (process)
      process->SetRunOncePackage(g_createdPackage, actor);
  }

  void InjectRecoverPackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor) return;

    g_targetActor = actor;
    g_createdPackage = SG::Forms::GetRecoverPackage();   // From ESP

    if (g_createdPackage->packTarg)
      g_createdPackage->packTarg->target.handle = from->GetHandle();  // Dynamic target

    auto* process = actor->GetActorRuntimeData().currentProcess;
    if (process)
      process->SetRunOncePackage(g_createdPackage, actor);
  }
}
