#include "pch.h"

#include <thread>
#include <atomic>

#include "Systems/SchedulerSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/DelaySystem.h"
#include "Systems/EscapeSystem.h"

#include "Utils/DebugKey.h"

namespace SG::Systems::Scheduler {
  namespace {
    std::jthread worker;
    std::atomic_bool running{ false };

    constexpr std::uint32_t kTickRate = 500;

    void Process() {
      Delay::Update();
      Debug::Update();

      std::vector<RE::Actor*> removeList;

      Registry::RuntimeCache::ForEachActorState(
        [&](RE::Actor* actor, ActorState& state) {
          if (!actor) return;

          Escape::Update(actor, state);

          if (state.actorState == YieldState::Finished) {
            removeList.push_back(actor);
            return;
          }
      });

      for (auto* actor : removeList)
        Registry::RuntimeCache::RemoveActorState(actor);
    }

    void Tick(std::stop_token stopToken) {
      while (!stopToken.stop_requested()) {
        std::this_thread::sleep_for(
          std::chrono::milliseconds(kTickRate)
        );

        if (!running.load()) break;

        SKSE::GetTaskInterface()->AddTask([]() {
          Process();
        });
      }
    }
  }

  void Start() {
    if (running.exchange(true))
      return;

    logger::info("Started Scheduler");

    worker = std::jthread(
      [](std::stop_token stopToken) {
        Tick(stopToken);
      }
    );
  }

  void Stop() {
    if (!running.exchange(false))
      return;

    worker.request_stop();

    if (worker.joinable())
      worker.join();
  }
}
