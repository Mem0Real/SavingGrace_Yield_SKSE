#include "pch.h"

#include "Hooks/YieldHitHook.h"

#include "Utils/YieldUtils.h"

namespace SG::Hooks{
  void YieldHit::ProcessHitEvent::thunk(
    RE::Actor* target,
    RE::HitData* hitData
  ) {
    logger::info("YieldHit hook fired");

    if (!target || !hitData)
      return func(target, hitData);

    // Disable stagger if npc is yielding (prevents animation break)
    if (Utils::YieldUtils::IsYielded(target)) {
      hitData->pushBack = 0.0f;
      hitData->stagger = static_cast<uint32_t>(0.00);
    }

    func(target, hitData);
  }

  void YieldHit::Install() {
    auto addr =
      REL::RelocationID(37673, 38627).address() +
      REL::Relocate(0x3C0, 0x4A8);

    logger::info("Hook addr {:X}", addr);

    stl::write_thunk_call<ProcessHitEvent>(addr);

    logger::info("YieldHit hook installed");
  }
}
