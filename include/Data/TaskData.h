#pragma once

#include <functional>

namespace RE {
  class Actor;
}

namespace SG {
 struct DelayedTask {
    RE::ActorHandle actor;

    float executeTime = 0.0f;

    std::function<void(RE::Actor*)> callback;
  };
}
