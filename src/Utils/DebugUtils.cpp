#include "pch.h"

#include "Utils/DebugUtils.h"
#include "Data/SharedData.h"

namespace SG::Debug {

  using namespace SG::Shared;

  void DumpAddresses() {
    REL::Relocation<std::uintptr_t> addr{ RELOCATION_ID(38819, 39849) };

    logger::info("Module Base = {:X}", REL::Module::get().base());
    logger::info("SetRunOncePackage = {:X}", addr.address());
  }

  void PutPackage(RE::Actor* actor) {
    if (!actor) return;

    g_targetActor = actor;

    g_createdPackage = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFlee);

    logger::info("Package {:X}", reinterpret_cast<uintptr_t>(g_createdPackage));

    actor->PutCreatedPackage(g_createdPackage, false, false, false);

    actor->EvaluatePackage(true, true);

    RE::SendHUDMessage::ShowHUDMessage("F5: custom flee package");
    logger::info("F5: Package put in");
  }

  void InjectPackage(RE::Actor* actor) {
    if (!actor) return;

    g_targetActor = actor;

    g_createdPackage =
      RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kAvoidPlayer);

    logger::info("Package {:X}", reinterpret_cast<uintptr_t>(g_createdPackage));

    auto* process = actor->GetActorRuntimeData().currentProcess;
    if (!process) return;

    process->SetRunOncePackage(g_createdPackage, actor);

    actor->EvaluatePackage(true, true);

    RE::SendHUDMessage::ShowHUDMessage("F6: CK Flee Package");
  }

  void HaltCombat(RE::Actor* actor) {
    if (!actor) return;

    actor->StopCombat();
    actor->StopAlarmOnActor();

  }
}
