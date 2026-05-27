#pragma once

#include <functional>

namespace RE {
  class Actor;
}

namespace SG::Systems::Delay {

  void Update();

  void DelayedCall(
    RE::Actor* actor,
    float seconds,
    std::function<void(RE::Actor*)>
      callback
  );
}
