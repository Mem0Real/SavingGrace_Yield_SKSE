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
      Registry::RuntimeCache::ForEachActorState(
        [&](RE::Actor* actor, ActorState& state) {
          if (!actor) return;

          logger::info("{} update tick.", actor->GetName());
          Yield::Update(actor, state);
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
