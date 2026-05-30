#include "pch.h"

#include "Utils/GameTime.h"

namespace SG::Utils {
  float GameTime::GetRuntime() {
    return static_cast<float>(RE::GetDurationOfApplicationRunTime());
  }
}
