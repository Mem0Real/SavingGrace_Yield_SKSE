#include "pch.h"

#include "Systems/TransitionSystem.h"

#include "Data/ActorState.h"
#include "Data/SharedData.h"
#include "Data/YieldType.h"
#include "Systems/CombatSystem.h"
#include "Systems/YieldSystem.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Transition {
  namespace Combat = Systems::Combat;
  namespace Yield = Systems::Yield;

  void Update(RE::Actor* actor, ActorState& state) {
    auto* player = RE::PlayerCharacter::GetSingleton();
    if (!player) return;

    const float now = Utils::GameTime::Now();
    const bool timeout = now >= state.nextStateTime;

    if (!state.combatFlushed && now >= state.flushCombatTime) {
      Combat::FlushNearbyCombat(actor);
      state.combatFlushed = true;
    }

    switch(state.yieldState) {
      case YieldState::Bleedout:
        if (!timeout) return;

        logger::info("Get up");
        Yield::GetUp(actor);
        break;

      case YieldState::GetUp:
        if (!timeout) return;
        logger::info("Flee.....");
        Yield::EnterFlee(actor);
        break;

      case YieldState::Flee: {
        if (!timeout) return;

        auto distance = actor->GetPosition().GetDistance(player->GetPosition());
        const bool farEnough = distance >= YieldData::k_safeDistance;

        const float maxFleeTime = state.nextStateTime + YieldData::k_maxFleeDuration;

        if (!farEnough && now < maxFleeTime) return;

        Yield::EnterCower(actor);
        break;
      }

      case YieldState::Cower:
        if (now < state.nextStateTime) return;
        Yield::EnterRecover(actor);
        break;

        /* It's a bit complicated for interact.
           Since we can interact with the npc during any of the phases, it's hard to make the transition smooth
           unless we provide timers for each */


      case YieldState::Recover: {
        switch (state.recoverPhase) {
          case RecoverPhase::CleanUp:
            // Get up animation
            state.recoverPhase = RecoverPhase::ThankPlayer;
          break;

          case RecoverPhase::ThankPlayer:
            // SayToPlayer..
            state.recoverPhase = RecoverPhase::Escape;
          break;

          case RecoverPhase::Escape:
            if (!timeout) return;

            auto distance = actor->GetPosition().GetDistance(player->GetPosition());
            const bool farEnough = distance >= YieldData::k_recoverDistance;

            if (timeout || farEnough) Yield::Exit(actor);
          break;
        }
      }
    }
  }
}
