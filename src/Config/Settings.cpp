#include "pch.h"
#include "Config/Settings.h"

namespace SG::Config {
  float Settings::GetYieldHealthThreshold() const {
    switch (yieldChancePreset) {
      case YieldChancePreset::Cowardly:
        return 0.70f;

      case YieldChancePreset::Balanced:
        return 0.95f;

      case YieldChancePreset::Strict:
        return 0.30f;

      case YieldChancePreset::Realistic:
        return 0.85f;

      case YieldChancePreset::Custom:
        return advYieldHealthThreshold;

    }
    return advYieldHealthThreshold;
  }

  float Settings::GetSafeDistance() const {
    switch (fleeDistancePreset) {
      case FleeDistancePreset::None:
        return 0.0f;

      case FleeDistancePreset::Short:
        return 400.0f;

      case FleeDistancePreset::Mid:
        return 800.0f;

      case FleeDistancePreset::Far:
        return 1600.0f;

      case FleeDistancePreset::Custom:
        return advSafeDistance;

    }
    return advSafeDistance;
  }

  float Settings::GetCowerDuration() const {
    switch (cowerDurationPreset) {
      case CowerDurationPreset::Short:
        return 15.0f / 360.0f;

      case CowerDurationPreset::Mid:
        return 45.0f / 360.0f;

      case CowerDurationPreset::Long:
        return 90.0f / 360.0f;

      case CowerDurationPreset::Custom:
        return advCowerDuration;

    }
    return advCowerDuration;
  }

  float Settings::GetRecoverDuration() const {
    switch (recoveryDurationPreset) {
      case RecoveryDurationPreset::Short:
        return 30.0f / 360.0f;

      case RecoveryDurationPreset::Mid:
        return 120.0f / 360.0f;

      case RecoveryDurationPreset::Long:
        return 300.0f / 360.0f;

      case RecoveryDurationPreset::Custom:
        return advRecoverDuration;

    }
    return advRecoverDuration;
  }

  float Settings::GetRecoverDistance() const {
    // Not currently backed by a preset; always uses advanced value.
    return advRecoverDistance;
  }

  std::pair<float, float> Settings::GetFleeDistances() const {
    switch (fleeDistancePreset) {
      case FleeDistancePreset::None:
        return { 0.0f, 0.0f };

      case FleeDistancePreset::Short:
        return { 2000.0f, 5000.0f };

      case FleeDistancePreset::Mid:
        return { 5000.0f, 10000.0f };

      case FleeDistancePreset::Far:
        return { 8000.0f, 20000.0f };

      case FleeDistancePreset::Custom:
        return { advFleeFromDist, advFleeToDist };

    }
    return { advFleeFromDist, advFleeToDist };
  }

  Settings& Settings::Get() {
    static Settings instance;
    return instance;
  }
}
