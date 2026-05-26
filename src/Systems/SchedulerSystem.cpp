#include "pch.h"

#include "Systems/SchedulerSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/YieldSystem.h"

namespace SG::Systems::Scheduler {

  namespace {
    inline bool running = false;

    constexpr std::uint32_t kTickRate = 500;

    void Process() {

      auto currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();

      Registry::RuntimeCache::ForEachActorState(
        [&](RE::Actor* actor, ActorState& state) {

        if (!actor) return;

        if (currentTime < state.nextStateTime) return;

        switch (state.actorState) {
          case YieldState::Bleedout: {

            Systems::Yield::EnterFlee(actor);

            break;
          }

          case YieldState::Flee: {

            auto* player = RE::PlayerCharacter::GetSingleton();

            if (!player) return;

            auto distance = actor->GetPosition().GetDistance(player->GetPosition());

            if (distance >= 2000.0f)
              Systems::Yield::EnterCower(actor);

            break;
          }

          default:
            break;
        }
      });
    }

    void Tick() {

      while (running) {

        std::this_thread::sleep_for(
          std::chrono::milliseconds(
            kTickRate
          )
        );

        SKSE::GetTaskInterface()->AddTask(
          []() {
            Process();
          }
        );
      }
    }
  }

  void Start() {
    if (running)
      return;

    running = true;

    std::thread(Tick).detach();
  }

  void Stop() {
    running = false;
  }
}
