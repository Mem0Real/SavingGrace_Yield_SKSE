#pragma once

namespace SG::Serialization {
  static void Save(SKSE::SerializationInterface* intfc);
  static void Load(SKSE::SerializationInterface* intfc);

  void Register();
}
