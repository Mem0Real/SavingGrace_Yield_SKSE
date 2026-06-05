#include "pch.h"

#include "Core/Events.h"
#include "Forms/FormLocator.h"
#include "Hooks/ActivateTextHook.h"
#include "Hooks/HostilityHook.h"
#include "Hooks/PackageHook.h"
#include "Registry/RuntimeCache.h"
#include "Serialization/Serialization.h"
#include "Systems/SchedulerSystem.h"
#include "Utils/DebugUtils.h"

void MessageRouter(SKSE::MessagingInterface::Message* message) {
  switch (message->type) {
    case SKSE::MessagingInterface::kDataLoaded:
      SG::Core::Events::Register(); // Entry Point
      SG::Hooks::ActivateText::Install();
      SG::Forms::LoadForms();
      break;

    case SKSE::MessagingInterface::kPostLoadGame:
      // logger::info("Post load game");
      SG::Systems::Scheduler::Start();
      break;

    case SKSE::MessagingInterface::kNewGame:
      SG::Registry::RuntimeCache::Clear();
      break;

    default:
      break;
  }
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* skse) {
  SKSE::Init(skse);
  SKSE::AllocTrampoline(64);

  SG::Serialization::Register();
  SG::Hooks::Hostility::Install();
  // SG::Hooks::Package::Install();

  SKSE::GetMessagingInterface()->RegisterListener(MessageRouter);
  return true;
}
