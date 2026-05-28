#include "pch.h"

#include "Core/Events.h"
#include "Forms/FormLocator.h"
#include "Hooks/ActivateTextHook.h"
#include "Systems/AliasSystem.h"
#include "Systems/SchedulerSystem.h"

using namespace SG;

void MessageRouter(SKSE::MessagingInterface::Message* message) {
  if (message->type != SKSE::MessagingInterface::kDataLoaded)
    return;

  logger::info("Saving Grace SKSE loaded!");

  Forms::LoadForms();
  Core::Events::Register();
  Systems::Alias::Initialize();
  Systems::Scheduler::Start();

  Hooks::ActivateText::Install();
}


SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* skse) {
  SKSE::Init(skse);
  SKSE::GetMessagingInterface()->RegisterListener(MessageRouter);

  SKSE::AllocTrampoline(1 << 7);
  return true;
}
