#include "pch.h"

#include "Core/Hooks.h"

#include "Hooks/ActivateTextHook.h"
#include "Hooks/HostilityHook.h"
#include "Hooks/StaggerHook.h"

namespace SG::Core::Hooks {
  namespace Hook = SG::Hooks;

  void Register() {
    Hook::ActivateText::Install();
    Hook::Hostility::Install();
    Hook::Stagger::Install();
  }
}
