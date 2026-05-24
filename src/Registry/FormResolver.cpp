#include "pch.h"

#include "Registry/FormResolver.h"

namespace SG::Registry {
  RE::TESForm* FormResolver::GetForm(
    std::string_view pluginName,
    RE::FormID formID
  ) {
    return RE::TESDataHandler::GetSingleton()->LookupForm(formID, pluginName);
  }
}
