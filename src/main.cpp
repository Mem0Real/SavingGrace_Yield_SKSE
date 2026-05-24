#include "pch.h"

#include "Core/Events.h"

void MessageRouter(SKSE::MessagingInterface::Message* message) {
  if (message->type == SKSE::MessagingInterface::kDataLoaded)
    logger::info("Saving Grace SKSE loaded!");

  SG::Core::Events::Register();
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* skse) {
    SKSE::Init(skse);
    SKSE::GetMessagingInterface()->RegisterListener(MessageRouter);

    return true;
}
