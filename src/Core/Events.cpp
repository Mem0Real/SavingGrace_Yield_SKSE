#include "pch.h"

#include "Core/Events.h"

#include "Events/DeathEventHandler.h"
#include "Events/InputEventHandler.h"
#include "Events/HitEventHandler.h"

namespace SG::Core {
  void Events::Register() {
    auto* source = RE::ScriptEventSourceHolder::GetSingleton();
    if (!source) return;

    source->AddEventSink(SG::Events::HitEventHandler::GetSingleton());
    source->AddEventSink(SG::Events::DeathEventHandler::GetSingleton());

    if (auto* input = RE::BSInputDeviceManager::GetSingleton())
      input->AddEventSink(SG::Events::InputEventHandler::GetSingleton());
  }
}
