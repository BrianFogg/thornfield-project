#pragma once
#include "TelemetrySnapshot.h"

#include <thread>
#include <mutex>
#include <condition_variable>
#include <optional>
#include <atomic>

class TelemetryPublisher {
private:
    std::thread worker;
    std::mutex mutex;
    std::atomic<bool> running{false};
    std::condition_variable awake_worker;
    std::optional<TelemetrySnapshot> latest_snapshot;

    void WorkerLoop();

public:
    TelemetryPublisher() = default;
    ~TelemetryPublisher();

    void Start();
    void Stop();
    void Publish(const TelemetrySnapshot& snapshot);
};