#include "pch.h"

#include "Config/IniParser.h"

namespace SG::Config {
  bool IniParser::Load() {
    CSimpleIniA ini;
    // if (ini.LoadFile(path) < 0) return false;

    // Settings::enableCower = ini.GetBoolValue("General", "EnableCower", true);
    // Settings::yieldThreshold = static_cast<float>(
    //   ini.GetDoubleValue("General", "YieldThreshold", 0.95)
    // );

    return true;
  }
}
