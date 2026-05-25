#include "pch.h"

#include "Core/Events.h"
#include "Forms/FormLocator.h"
#include "Systems/AliasSystem.h"

void MessageRouter(SKSE::MessagingInterface::Message* message) {
  if (message->type == SKSE::MessagingInterface::kDataLoaded)
    logger::info("Saving Grace SKSE loaded!");

  SG::Forms::LoadForms();
  SG::Core::Events::Register();
  SG::Systems::Alias::Initialize();
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* skse) {
  SKSE::Init(skse);
  SKSE::GetMessagingInterface()->RegisterListener(MessageRouter);

  return true;
}
