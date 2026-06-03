#include "pch.h"

#include "Data/SharedData.h"

namespace SG::YieldData {
  void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor || !from) return;

    auto* fleePkg = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFlee);
    if (!fleePkg) return;

    fleePkg->packData.packType = RE::PACKAGE_TYPE::kFlee;
    fleePkg->packData.packFlags.set(RE::PACKAGE_DATA::GeneralFlag::kIgnoreCombat);

    // Set flee target to `from`
    if (!fleePkg->packTarg)
      fleePkg->packTarg = new RE::PackageTarget();

    fleePkg->packTarg->targType = 0;  //kRef - reference handle
    fleePkg->packTarg->target.handle = RE::ObjectRefHandle(from);

    actor->PutCreatedPackage(fleePkg, false, false, false);
  }
}
