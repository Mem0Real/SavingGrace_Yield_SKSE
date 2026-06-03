#include "pch.h"

#include "Data/SharedData.h"

namespace SG::YieldData {

  using namespace SG::Shared;

  void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor || !from) return;

    g_targetActor = actor;

    g_createdPackage = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFleeNotCombat);
    if (!g_createdPackage) {
      logger::error("Error creating package");
      return;
    }

    // Set package type to Flee
    g_createdPackage->packData.packType = RE::PACKAGE_TYPE::kFleeNotCombat;

    g_createdPackage->packData.packFlags.set(RE::PACKAGE_DATA::GeneralFlag::kMustComplete);
    g_createdPackage->packData.packFlags.set(RE::PACKAGE_DATA::GeneralFlag::kIgnoreCombat);

    g_createdPackage->packData.packFlags.set(RE::PACKAGE_DATA::GeneralFlag::kPreferredSpeed);
    g_createdPackage->packData.maxSpeed.set(RE::PACKAGE_DATA::PreferredSpeed::kRun);

    // g_createdPackage->packData.interruptOverrideType.set(RE::PACKAGE_DATA::InterruptFlag::kNone);

    // Set the flee target (who to run FROM)
    if (!g_createdPackage->packTarg) {
      g_createdPackage->packTarg = new RE::PackageTarget();
    }
    g_createdPackage->packTarg->targType = 0;  // kRef — reference handle
    g_createdPackage->packTarg->target.handle = RE::ObjectRefHandle(from);

    int32_t fleeDist = 8000;
    g_createdPackage->packTarg->value = fleeDist;
    // g_createdPackage->packTarg->pad14 = 8000;

    // g_createdPackage->packTarg->pad01 = 8000;

    // Optional but good: unset weapon, always sneak for a scared look
    // Not accessible through headers, so rely on CreatePackage defaults.

    actor->PutCreatedPackage(g_createdPackage, true, true, false);
  }}
