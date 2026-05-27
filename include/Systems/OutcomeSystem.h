#pragma once

namespace RE {
  class Actor;
}

namespace SG::Systems::Outcome {
  void Spare(RE::Actor* actor);
  void Confiscate(RE::Actor* actor);
  void Execute(RE::Actor* actor);
}
