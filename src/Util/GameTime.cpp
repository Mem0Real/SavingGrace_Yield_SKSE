#include "pch.h"

#include "Util/GameTime.h"

namespace SG::Util {
  float GameTime::GetRuntime() {
    return static_cast<float>(RE::GetDurationOfApplicationRunTime());
  }
}
