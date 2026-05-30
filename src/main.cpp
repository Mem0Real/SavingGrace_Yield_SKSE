#include "pch.h"

#include "Core/Events.h"

#include "Forms/FormLocator.h"

#include "Hooks/ActivateTextHook.h"
#include "Hooks/HostilityHook.h"

#include "Registry/RuntimeCache.h"

#include "Systems/AliasSystem.h"
#include "Systems/SchedulerSystem.h"

using namespace SG;

void MessageRouter(SKSE::MessagingInterface::Message* message) {
  switch (message->type) {
    case SKSE::MessagingInterface::kDataLoaded:
      logger::info("Saving Grace - Yield loaded!");

      Forms::LoadForms();

      Core::Events::Register();

      Systems::Alias::Initialize();
      Systems::Scheduler::Start();

      Hooks::ActivateText::Install();

      break;

    case SKSE::MessagingInterface::kPostLoadGame:
      logger::info("Post load game.");
      Registry::RuntimeCache::Clear();
      break;

    case SKSE::MessagingInterface::kNewGame:
      logger::info("New Game.");
      Registry::RuntimeCache::Clear();
      break;

    default:
      break;
  }
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* skse) {
  SKSE::Init(skse);
  SKSE::AllocTrampoline(64);

  SG::Hooks::Hostility::Install();

  SKSE::GetMessagingInterface()->RegisterListener(MessageRouter);

  return true;
}
