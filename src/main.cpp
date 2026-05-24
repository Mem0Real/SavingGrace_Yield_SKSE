void MessageRouter(SKSE::MessagingInterface::Message* message) {
  if (message->type == SKSE::MessagingInterface::kDataLoaded)
    logger::info("Saving Grace SKSE loaded!");
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* skse) {
    SKSE::Init(skse);

    SKSE::GetMessagingInterface()->RegisterListener(MessageRouter);

    logger::info("Plugin loaded");
    return true;
}
