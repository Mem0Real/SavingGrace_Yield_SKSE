#include "pch.h"

#include <atomic>
#include <thread>

#include "Systems/SchedulerSystem.h"

#include "Data/ActorState.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/TransitionSystem.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Scheduler {
  namespace {
    std::jthread worker;
    std::atomic_bool running{ false };

    constexpr std::uint32_t kTickRate = 500;

    void Process(float now) {
      std::vector<RE::Actor*> removeList;
      removeList.reserve(32);

      Registry::RuntimeCache::ForEachActorState(
        [&](RE::Actor* actor, ActorState& state) {
          if (!actor) return;

          switch (state.yieldState) {
            case YieldState::Bleedout:
            case YieldState::GetUp:
            case YieldState::Cower:
              actor->InitiateDoNothingPackage();
              break;

            default:
            break;
          }
          // Sleeping actor[WAS COMMENTED BEFORE]
          // if (state.nextUpdateTime > 0.0f && now < state.nextUpdateTime)
          //   return;

          Transition::Update(actor, state);

          if (state.yieldState == YieldState::Finished)
            removeList.push_back(actor);
        });

      for (auto* actor : removeList) {
        Registry::RuntimeCache::RemoveActorState(actor);

        logger::info("Removed {} from registry.",
          actor ? actor->GetName() : "<null>");
      }
    }

    void Tick(std::stop_token stopToken) {
      while (!stopToken.stop_requested()) {

        std::this_thread::sleep_for(
          std::chrono::milliseconds(kTickRate));

        if (!running.load())
          break;

        SKSE::GetTaskInterface()->AddTask([]() {
          Process(Utils::GameTime::Now());
        });
      }
    }
  }

  void Start() {
    if (running.exchange(true))
      return;

    logger::info("Started Scheduler");

    worker = std::jthread([](std::stop_token stopToken) {
        Tick(stopToken);
    });
  }

  void Stop() {
    if (!running.exchange(false))
      return;

    worker.request_stop();

    if (worker.joinable())
      worker.join();

    logger::info("Stopped Scheduler");
  }
}
