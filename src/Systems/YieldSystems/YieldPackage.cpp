#include "pch.h"

#include "Data/SharedData.h"

namespace SG::YieldData {

  using namespace SG::Shared;

  void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor || !from) return;

    // auto* fleePkg = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFlee);
    g_targetActor = actor;

    g_createdPackage = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFlee);

    if (!g_createdPackage) {
      logger::error("Flee package could\'t be created.");
      return;
    }

    g_createdPackage->packData.packType = RE::PACKAGE_TYPE::kFlee;
    g_createdPackage->packData.packFlags.set(RE::PACKAGE_DATA::GeneralFlag::kIgnoreCombat);

    // Set flee target to `from`
    if (!g_createdPackage->packTarg) {
      g_createdPackage->packTarg = new RE::PackageTarget();
      logger::info("Added new package target");
    }

    g_createdPackage->packTarg->targType = 0;  //kRef - reference handle
    g_createdPackage->packTarg->target.handle = RE::ObjectRefHandle(from);

    actor->PutCreatedPackage(g_createdPackage, false, false, false);

    logger::info("just put the package into {}", actor->GetName());
  }
}
