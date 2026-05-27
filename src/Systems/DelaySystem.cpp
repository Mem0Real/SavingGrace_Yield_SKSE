#include "pch.h"

#include "Systems/DelaySystem.h"

#include "Data/TaskData.h"

namespace SG::Systems::Delay {
  namespace {
    inline std::vector <DelayedTask> tasks;
  }

  void DelayedCall(RE::Actor* actor, float seconds,
    std::function<void(RE::Actor*)> callback
  ) {
    if (!actor) return;

    DelayedTask task;

    task.actor = actor->GetHandle();
    task.executeTime = RE::Calendar::GetSingleton()->GetHoursPassed() + (seconds / 360.0f);
    task.callback = std::move(callback);

    tasks.push_back(std::move(task));
  }

  void Update() {
    const float currentTime = RE::Calendar::GetSingleton()->GetHoursPassed();

    for (auto it = tasks.begin(); it != tasks.end();) {
      if (currentTime < it->executeTime) {
        ++it;
        continue;
      }

      auto actor = it->actor.get().get();
      if (actor && it->callback)
        it->callback(actor);

      it = tasks.erase(it);
    }
  }
}
