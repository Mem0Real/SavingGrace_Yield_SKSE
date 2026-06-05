#include "pch.h"

#include "Utils/GameTime.h"

namespace SG::Utils {
  float GameTime::GetRuntime() {
    return static_cast<float>(RE::GetDurationOfApplicationRunTime());
  }

  float GameTime::Now() {
    return RE::Calendar::GetSingleton()->GetHoursPassed();
  }
}
