#include "pch.h"

#include "Core/Events.h"

#include "Forms/FormLocator.h"

#include "Hooks/ActivateTextHook.h"
#include "Hooks/HostilityHook.h"

#include "Registry/RuntimeCache.h"

#include "Serialization/Serialization.h"

#include "Systems/AliasSystem.h"
#include "Systems/SchedulerSystem.h"

void MessageRouter(SKSE::MessagingInterface::Message* message) {
  switch (message->type) {
    case SKSE::MessagingInterface::kDataLoaded:
      logger::info("Saving Grace - Yield loaded!");

      SG::Core::Events::Register();
      SG::Forms::LoadForms();
      SG::Hooks::ActivateText::Install();
      SG::Systems::Alias::Initialize();
      SG::Systems::Scheduler::Start();

      break;

    case SKSE::MessagingInterface::kPostLoadGame:
      logger::info("Post Load Game.");
      // Registry::RuntimeCache::Clear();
      SG::Systems::Alias::Initialize();
      SG::Systems::Alias::Restore();
      break;

    case SKSE::MessagingInterface::kNewGame:
      logger::info("New Game.");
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

  SKSE::GetMessagingInterface()->RegisterListener(MessageRouter);

  return true;
}
