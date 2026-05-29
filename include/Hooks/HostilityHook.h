#pragma once

namespace SG::Hooks {

  class Hostility {
  public:
    using IsHostileToActor_t = bool(*)(RE::Actor* a_this, RE::Actor* a_target);

    static bool IsHostileToActorHook (RE::Actor* a_this, RE::Actor* a_target);

    static inline IsHostileToActor_t _IsHostileToActor{ nullptr };

    static void Install();
  };
}
