#pragma once

#include <string>

namespace SG::Config {
  struct Settings;
}

namespace SG::Config::IniParser {
  std::string GetIniPath();

  bool Load();
  bool Save();
}
