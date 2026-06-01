#include "pch.h"

#include "Utils/DebugUtils.h"

namespace SG::Debug {
  void DumpAddresses() {
    REL::Relocation<std::uintptr_t> addr{ RELOCATION_ID(38819, 39849) };

    logger::info("Module Base = {:X}", REL::Module::get().base());
    logger::info("SetRunOncePackage = {:X}", addr.address());
  }

  void InjectPackage(RE::Actor* actor) {
    if (!actor) return;

    auto* package = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kDoNothing);

    auto* process = actor->GetActorRuntimeData().currentProcess;
    if (!process) return;

    process->SetRunOncePackage(package, actor);

    actor->EvaluatePackage(true, true);

    RE::SendHUDMessage::ShowHUDMessage("F6: Package injected");
  }

  void PutPackage(RE::Actor* actor) {
    if (!actor) return;

    auto* package = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kDoNothing);

    actor->PutCreatedPackage(package, false, false, false);
    actor->EvaluatePackage(true, true);

    RE::SendHUDMessage::ShowHUDMessage("F5: Package put in");
  }}
