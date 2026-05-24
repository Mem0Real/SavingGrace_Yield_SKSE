#include "pch.h"

#include "Core/Events.h"
#include "Events/HitEventHandler.h"

namespace SG::Core {
  void Events::Register() {
    auto* source = RE::ScriptEventSourceHolder::GetSingleton();
    if (!source) return;

    source->AddEventSink(SG::Events::HitEventHandler::GetSingleton());
  }
}
