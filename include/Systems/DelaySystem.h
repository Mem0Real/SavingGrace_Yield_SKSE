#pragma once

#include <functional>

namespace SG::Systems {
  void Delayed(
    RE::ActorHandle actor,
    float gameHoursFromNow,
    std::function<void(RE::Actor*)> callback
  );

  void StartDelayed();
  void StopDelayed();
}
