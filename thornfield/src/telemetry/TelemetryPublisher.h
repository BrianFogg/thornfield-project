#pragma once
#include "TelemetrySnapshot.h"
#include "TelemetrySocket.h"
#include "TelemetryMap.h"

#include <thread>
#include <mutex>
#include <condition_variable>
#include <optional>
#include <atomic>
#include <cstdint>

class TelemetryPublisher {
private:
    std::thread worker;
    std::mutex mutex;
    std::atomic<bool> running{false};
    std::condition_variable awake_worker;
    std::optional<TelemetrySnapshot> latest_snapshot;
    std::optional<TelemetryMap> latest_map;
    TelemetrySocket socket;

    bool map_pending = false;
    std::uint64_t map_revision = 0;

    void WorkerLoop();

public:
    TelemetryPublisher() = default;
    ~TelemetryPublisher();

    void Start();
    void Stop();
    void Publish(const TelemetrySnapshot& snapshot);
    void PublishMap(const TelemetryMap& map);
};