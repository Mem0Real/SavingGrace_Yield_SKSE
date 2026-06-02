#pragma once

#include <functional>
#include <thread>
#include <chrono>

namespace SG::Systems {
  inline void Delayed(float realSeconds, std::function<void()> fn) {
    std::thread([fn, realSeconds]() {
      std::this_thread::sleep_for(
        std::chrono::milliseconds(static_cast<int>(realSeconds * 1000))
      );

      SKSE::GetTaskInterface()->AddTask([fn]() { fn(); });
    }).detach();
  }
}
