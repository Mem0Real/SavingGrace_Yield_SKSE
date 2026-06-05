#pragma once

namespace RE {
  class Actor;
}

namespace SG::Systems::CleanUp {
  void Actor(RE::Actor* actor);
  void Animation(RE::Actor* actor);
  void Flags(RE::Actor* actor);
  void UIElements(RE::Actor* actor, bool blocked = false);
  void Clean(RE::Actor* actor);
}
