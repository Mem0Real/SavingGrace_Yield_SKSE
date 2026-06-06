#include "pch.h"

#include "Hooks/StaggerHook.h"

#include "Utils/YieldUtils.h"

namespace SG::Hooks{
  void Stagger::Thunk(
    RE::Actor* target,
    RE::HitData* hitData
  ) {
    if (!target || !hitData)
      return func(target, hitData);

    // Disable stagger if npc is yielding (prevents animation break)
    if (Utils::YieldUtils::IsYielded(target)) {
      hitData->pushBack = 0.0f;
      hitData->stagger = static_cast<uint32_t>(0.00);
    }

    func(target, hitData);
  }

  void Stagger::Install() {
    stl::write_thunk_call<Stagger>(
      REL::RelocationID(37673, 38627).address() +
      REL::Relocate(0x3C0, 0x4A8)
    );
  }
}
