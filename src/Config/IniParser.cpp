#include "pch.h"

#include "Config/IniParser.h"

namespace SG::Config {
  bool IniParser::Load() {
    constexpr auto path = L"Data/SKSE/Plugins/SavingGrace_Yield.ini";

    CSimpleIniA ini;

    ini.SetUnicode();

    if (ini.LoadFile(path) < 0)
      return false;

    return true;
  }
}
