#include "pch.h"

#include "Data/SharedData.h"

namespace SG::YieldData {

  using namespace SG::Shared;

  void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor || !from) {
      logger::error("BuildFleePackage: null args");
      return;
    }

    // ── Primary: Create a proper flee package ──
    auto* fleePkg = RE::TESPackage::CreatePackage(RE::PACKAGE_PROCEDURE_TYPE::kFleeNotCombat);
    if (fleePkg) {
      fleePkg->packData.packType = RE::PACKAGE_TYPE::kFlee;
      fleePkg->packData.packFlags.set(RE::PACKAGE_DATA::GeneralFlag::kIgnoreCombat);

      if (fleePkg->packTarg) {
        fleePkg->packTarg->targType = 0;
        fleePkg->packTarg->target.handle = RE::ObjectRefHandle(from);
      }

      actor->PutCreatedPackage(fleePkg, false, false, false);
      logger::info("BuildFleePackage: Package created and applied for {}", actor->GetName());
      return;
    }

    // ── Fallback: CreatePackage failed — use InitiateFlee (vtable, no RELOCATION_ID) ──
    logger::warn("BuildFleePackage: CreatePackage failed — falling back to InitiateFlee for {}",
      actor->GetName());

  }
}
