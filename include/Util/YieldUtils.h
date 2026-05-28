#pragma once

#include "Data/YieldType.h"

inline bool IsYieldedState(SG::YieldState state) {
  switch (state) {
    case SG::YieldState::Bleedout:
    case SG::YieldState::Flee:
    case SG::YieldState::Cower:
    case SG::YieldState::Recover:
      return true;

    default:
      return false;
  }
}
