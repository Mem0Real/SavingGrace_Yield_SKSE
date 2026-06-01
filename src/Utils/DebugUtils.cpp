#include "pch.h"

#include "Utils/DebugUtils.h"
#include "Data/SharedState.h"
#include "Forms/FormLocator.h"

namespace SG::Debug {

  void DumpAddresses() {
    REL::Relocation<std::uintptr_t> addr{ RELOCATION_ID(38819, 39849) };

    logger::info("Module Base = {:X}", REL::Module::get().base());
    logger::info("SetRunOncePackage = {:X}", addr.address());
  }

  void InjectPackage(RE::Actor* actor) {
    if (!actor) return;

    Shared::g_targetActor = actor;

    Shared::g_createdPackage = Forms::GetCowerPackage();

      // RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kAvoidPlayer);

    logger::info("Package {:X}", reinterpret_cast<uintptr_t>(Shared::g_createdPackage));

    auto* process = actor->GetActorRuntimeData().currentProcess;
    if (!process) return;

    process->SetRunOncePackage(Shared::g_createdPackage, actor);

    actor->EvaluatePackage(true, true);

    RE::SendHUDMessage::ShowHUDMessage("F6: Cower");
    logger::info("F6: Package injected");
  }

  void PutPackage(RE::Actor* actor) {
    if (!actor) return;

    Shared::g_targetActor = actor;

    Shared::g_createdPackage = Forms::GetFleePackage();

      // RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFlee);

    logger::info("Package {:X}", reinterpret_cast<uintptr_t>(Shared::g_createdPackage));

    actor->PutCreatedPackage(Shared::g_createdPackage, false, false, false);

    actor->EvaluatePackage(true, true);

    RE::SendHUDMessage::ShowHUDMessage("F5: Flee");
    logger::info("F5: Package put in");
  }
}
