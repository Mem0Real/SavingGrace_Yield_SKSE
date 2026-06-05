#include "pch.h"

#include <thread>
#include <atomic>

#include "Systems/SchedulerSystem.h"

#include "Data/ActorState.h"
#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/CombatSystem.h"
#include "Systems/TransitionSystem.h"
#include "Systems/YieldSystem.h"
#include "Utils/GameTime.h"

namespace SG::Systems::Scheduler {
  namespace {
    std::jthread worker;
    std::atomic_bool running{ false };

    constexpr std::uint32_t kTickRate = 500;

    void Process() {

      std::vector<RE::Actor*> removeList;

      Registry::RuntimeCache::ForEachActorState(
        [&](RE::Actor* actor, ActorState& state) {
          if (!actor) return;

          Transition::Update(actor, state);

          if (state.yieldState == YieldState::Finished) {
            removeList.push_back(actor);
            return;
          }
      });

      for (auto* actor : removeList){
        Registry::RuntimeCache::RemoveActorState(actor);
        logger::info("Removed {} from registry.", actor->GetName());
      }
    }

    void Tick(std::stop_token stopToken) {
      while (!stopToken.stop_requested()) {
        // auto now = Utils::GameTime::Now();
        // auto* state = Registry::RuntimeCache::FindActorState(actor);

        // if (state->nextUpdateTime && now < state->nextUpdateTime)
        //   return;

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
