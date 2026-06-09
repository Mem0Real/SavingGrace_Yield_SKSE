#include "pch.h"

#include "Config/IniParser.h"
#include "UI/Menu.h"
#include "Core/Events.h"
#include "Core/Hooks.h"
#include "Registry/RuntimeCache.h"
#include "Serialization/Serialization.h"
#include "Systems/SchedulerSystem.h"
#include "Utils/DebugUtils.h"

void MessageRouter(SKSE::MessagingInterface::Message* message) {
  switch (message->type) {
    case SKSE::MessagingInterface::kDataLoaded:
      SG::Config::IniParser::Load();
      SG::Core::Events::Register(); // Entry Point
      SG::Core::Hooks::Register();
      SG::UI::RegisterSettingsUI();
      break;

    case SKSE::MessagingInterface::kPostLoadGame:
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

  SKSE::AllocTrampoline(32);

  SG::Serialization::Register();

  SKSE::GetMessagingInterface()->RegisterListener(MessageRouter);
  return true;
}
