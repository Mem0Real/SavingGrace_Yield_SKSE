#pragma once

namespace RE {
  class Actor;
}

namespace SG::Systems::Escape {
  void StartEscape(RE::Actor* actor);
  bool IsEscaping(RE::Actor* actor);
}
