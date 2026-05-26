#include "pch.h"

#include "Systems/SchedulerSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/YieldSystem.h"

namespace SG::Systems::Scheduler {

  namespace {
    inline std::atomic<bool> running = false;

    constexpr float kTickRate = 0.5f;

    void Tick() {
      while (running) {

        auto currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();

        SKSE::GetTaskInterface()->AddTask([currentTime]() {

            Registry::RuntimeCache::ForEachActorState(
              [&](RE::Actor* actor, ActorState& state) {

                if (!actor) return;

                if (currentTime < state.nextStateTime) return;

                switch (state.actorState) {

                  case YieldState::Bleedout:
                    Systems::Yield::EnterFlee(actor);
                    break;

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
              }
            );
          }
        );

        std::this_thread::sleep_for(
          std::chrono::milliseconds(
            static_cast<int>(kTickRate * 1000)
          )
        );
      }
    }
  }

  void Start() {
    if (running) return;

    running = true;

    // std::thread(Tick).detach();
    //
    std::thread(Tick);
  }

  void Stop() {
    running = false;
  }
}
