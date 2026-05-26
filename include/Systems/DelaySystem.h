#pragma once

namespace RE {
  class Actor;
}

namespace SG::Systems::Delay {

  void DelayedFlee(
    RE::Actor* actor,
    float seconds
  );

  void DelayedCower(
    RE::Actor* actor,
    float seconds
  );

  void DelayedRecover(
    RE::Actor* actor,
    float seconds
  );
}
