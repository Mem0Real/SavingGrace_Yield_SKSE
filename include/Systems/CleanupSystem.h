#pragma once

namespace RE {
  class Actor;
}

namespace SG::Systems::Cleanup {
  void Animation(RE::Actor* actor);
  void UIElements(RE::Actor* actor);
  void Actor(RE::Actor* actor);
  void Clean(RE::Actor* actor, bool dead = false);
}
