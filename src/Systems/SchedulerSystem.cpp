#include "pch.h"

#include "Systems/SchedulerSystem.h"

#include "Data/ActorState.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/TransitionSystem.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Scheduler {

  namespace {
    std::jthread schedulerThread;
    std::atomic_bool running = false;

    constexpr auto kUpdateInterval =
      std::chrono::milliseconds(500);
  }

  void Start() {
    if (running.exchange(true))
      return;

    schedulerThread = std::jthread([](std::stop_token token) {

      while (!token.stop_requested()) {
        const float now = Utils::GameTime::Now();

        std::vector<RE::Actor*> removeList;
        removeList.reserve(32);

        Registry::RuntimeCache::ForEachActorState(
          [&](RE::Actor* actor, ActorState& state) {
            if (!actor) return;
            // Sleeping actor?
            if (state.nextUpdateTime > 0.0f && now < state.nextUpdateTime)
              return;

            Transition::Update(actor, state);

            if (state.yieldState == YieldState::Finished)
              removeList.push_back(actor);
          });

        for (auto* actor : removeList) {
          Registry::RuntimeCache::RemoveActorState(actor);
        }

        std::this_thread::sleep_for(kUpdateInterval);
      }
    });
  }

  void Stop() {
    if (!running.exchange(false))
      return;

    schedulerThread.request_stop();

    if (schedulerThread.joinable()) {
      schedulerThread.join();
    }
  }
}
