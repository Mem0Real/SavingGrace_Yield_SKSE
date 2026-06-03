#include "pch.h"

#include "Data/SharedData.h"
#include "Forms/FormLocator.h"

namespace SG::YieldData {

  using namespace SG::Shared;

  void BuildFleePackage(RE::Actor* actor, RE::Actor* from) {
    if (!actor || !from) {
      return;
    }
    auto* fleePackage = Forms::GetFleePackage();
    auto* fleeFarPackage = Forms::GetFleeFarPackage();

    auto* a = reinterpret_cast<std::uint8_t*>(fleePackage->data);
    auto* b = reinterpret_cast<std::uint8_t*>(fleeFarPackage->data);

    for (int i = 0; i < 256; i++) {
      if (a[i] != b[i]) {
        logger::info("DIFF byte[{}] CK={:02X} Far={:02X}", i, a[i], b[i]);
      }
    }
  }
}
