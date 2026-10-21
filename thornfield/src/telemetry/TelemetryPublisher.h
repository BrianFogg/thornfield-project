#pragma once
#include "TelemetrySnapshot.h"

class TelemetryPublisher {

public:
    TelemetryPublisher() = default;

    void Start();
    void Stop();
    void Publish(const TelemetrySnapshot& snapshot);
};