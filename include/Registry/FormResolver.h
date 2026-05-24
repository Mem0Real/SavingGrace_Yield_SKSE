#pragma once

#include <string_view>

namespace RE {
class TESForm;
}

namespace SG::Registry {
class FormResolver {
  public:
    static RE::TESForm *GetForm(std::string_view pluginName, RE::FormID formID);
  };
} // namespace SG::Registry
