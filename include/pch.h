#pragma once

#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>

#include <REL/Relocation.h>
#include <spdlog/sinks/basic_file_sink.h>

#include <thread>
#include <chrono>

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_set>
#include <memory>
#include <optional>
#include <span>

#include "SimpleIni.h"

using namespace std::literals;

namespace logger = SKSE::log;
