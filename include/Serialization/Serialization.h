#pragma once

namespace SG::Serialization {
  void Save(SKSE::SerializationInterface* intfc);
  void Load(SKSE::SerializationInterface* intfc);
  void Revert(SKSE::SerializationInterface* intfc);

  void Register();
}
