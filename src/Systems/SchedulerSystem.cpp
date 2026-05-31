#include "pch.h"

#include "Systems/SchedulerSystem.h"

#include "Data/YieldType.h"
#include "Registry/RuntimeCache.h"
#include "Systems/DelaySystem.h"
#include "Systems/EscapeSystem.h"

namespace SG::Systems::Scheduler {
  namespace {
    std::atomic_bool running { false };

    constexpr std::uint32_t kTickRate = 500;

    void Process() {
      Delay::Update();

      Registry::RuntimeCache::ForEachActorState(
        [&](RE::Actor* actor, ActorState& state) {
          if (!actor) return;

          Escape::Update(actor, state);
      });
    }

    void Tick() {
      while (running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(kTickRate));

        SKSE::GetTaskInterface()->AddTask([]() {
          Process();
        });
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
