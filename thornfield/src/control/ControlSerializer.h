#pragma once

#include <string>
#include "ControlMessages.h"

ControlRequest ParseControlRequest(const std::string& message);
std::string SerializeControlResponse(const ControlResponse& response);