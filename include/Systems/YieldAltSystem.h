#pragma once

namespace SG::Systems::YieldAlt {
  void EnterBleedout(RE::Actor*);
  void EnterFlee(RE::Actor*);
  void EnterCower(RE::Actor*);
  void EnterRecover(RE::Actor*);
  void EnterLastStand(RE::Actor*);
  void StopYield(RE::Actor*);
}
