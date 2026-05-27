#include "pch.h"

#include "Systems/DelaySystem.h"

#include "Systems/YieldSystem.h"

namespace SG::Systems::Delay {

  namespace {

    void RunDelayed(RE::Actor* actor, float seconds, std::function<void(RE::Actor*)> callback) {
      if (!actor) return;

      auto handle = actor->GetHandle();

      std::thread([handle, seconds, callback]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(seconds * 1000.0f)));

        SKSE::GetTaskInterface()->AddTask([handle, callback]() {
          auto actor = handle.get().get();
          if (!actor) return;

          callback(actor);
        });
      }).detach();
    }
  }

  void DelayedFlee(RE::Actor* actor, float seconds) {
    RunDelayed(actor, seconds, [](RE::Actor* actor) {
      Systems::Yield::EnterFlee(actor);
    });
  }

  void DelayedCower(RE::Actor* actor, float seconds) {
    RunDelayed(actor, seconds, [](RE::Actor* actor) {
      Systems::Yield::EnterCower(actor);
    });
  }

  void DelayedRecover(RE::Actor* actor, float seconds) {
    RunDelayed(actor, seconds, [](RE::Actor* actor) {
      Systems::Yield::EnterRecovery(actor);
    });
  }
}
