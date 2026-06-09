#pragma once

namespace SG::Debug{
  void DumpAddresses();
  void PutPackage(RE::Actor* actor);
  void InjectPackage(RE::Actor* actor);
  void HaltCombat(RE::Actor* actor);
}
