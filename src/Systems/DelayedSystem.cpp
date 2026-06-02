#include "pch.h"

#include "Systems/DelaySystem.h"

#include <mutex>
#include <thread>
#include <atomic>
#include <vector>

namespace {
  struct Task {
    RE::ActorHandle actor;
    float executeTime;    // game hrs
    std::function<void(RE::Actor*)> callback;
  };

  std::vector<Task> tasks;
  std::mutex tasksLock;
  std::atomic<bool> running { false };
  std::thread worker;

  void WorkerLoop() {
    while (running.load()) {
      std::this_thread::sleep_for(
        std::chrono::milliseconds(250)
      );

      SKSE::GetTaskInterface()->AddTask([]() {
        std::vector<Task> ready;

        // Lock, gather ready tasks, erase them from queue
        {
          std::lock_guard<std::mutex> lock(tasksLock);
          float now = RE::Calendar::GetSingleton()->GetHoursPassed();

          for(auto it = tasks.begin(); it != tasks.end();) {
            if (now >= it->executeTime) {
              ready.push_back(std::move(*it));
              it = tasks.erase(it);
            } else {
              ++it;
            }
          }
        }

        // Fire callbacks outside the lock
        for (auto& task : ready) {
          auto* actor = task.actor.get().get();
          if (actor && task.callback)
            task.callback(actor);
        }
      });
    }
  }
}

namespace SG::Systems {
  void StartDelayed() {
    if (running.exchange(true)) return;

    worker = std::thread(WorkerLoop);
    worker.detach();
  }

  void StopDelayed() {
    running.store(false);
  }

  void Delayed(
    RE::ActorHandle handle,
    float gameHoursFromNow,
    std::function<void(RE::Actor*)> callback
  ) {
    if (!handle) return;

    float executeTime = RE::Calendar::GetSingleton()->GetHoursPassed() + gameHoursFromNow;

    std::lock_guard<std::mutex> lock(tasksLock);
    tasks.push_back({ handle, executeTime, std::move(callback) });
  }
}
