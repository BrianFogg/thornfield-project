#pragma once
#include "TelemetrySnapshot.h"
#include "TelemetryMap.h"

std::string SerializeTelemetrySnapshot(const TelemetrySnapshot& snapshot);
std::string SerializeTelemetryMap(const TelemetryMap& map);