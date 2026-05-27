#pragma once

#include "Data/ActorState.h"

namespace RE {
    class Actor;
}

namespace SG::Systems::Yield {
  bool CanYield(RE::Actor* actor);
  bool HasYielded(RE::Actor* actor);

  void EnterBleedout(RE::Actor* actor);
  void EnterFlee(RE::Actor* actor);
  void EnterCower(RE::Actor* actor);
  void EnterRecovery(RE::Actor* actor);
  void EnterLastStand(RE::Actor* actor);

  void StopYield(RE::Actor* actor);

  void Reset(RE::Actor* actor);
  void Update(RE::Actor* actor, ActorState& state);
}
