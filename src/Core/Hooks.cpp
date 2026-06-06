#include "pch.h"

#include "Core/Hooks.h"

#include "Hooks/ActivateTextHook.h"
#include "Hooks/HostilityHook.h"
// #include "Hooks/PackageHook.h"
#include "Hooks/StaggerBlockHook.h"
#include "Hooks/HandleHealthDamageHook.h"
#include "Hooks/YieldHitHook.h"

namespace SG::Core::Hooks {
  namespace Hook = SG::Hooks;

  void Register() {
    Hook::ActivateText::Install();
    Hook::Hostility::Install();
    // Hook::Package::Install();
    // Hook::StaggerBlock::Install();
    // Hook::HandleHealthDamageHook::Install();
    Hook::YieldHit::Install();
  }
}
