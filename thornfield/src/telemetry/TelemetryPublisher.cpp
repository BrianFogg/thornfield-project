
#include "TelemetryPublisher.h"
#include "TelemetrySerializer.h"

#include <chrono>
#include <string>
#include <thread>
#include <utility>

TelemetryPublisher::~TelemetryPublisher(){
    Stop();
}

void TelemetryPublisher::Start(){
    if (running){return;}

    running = true;
    worker = std::thread([this](){
        WorkerLoop();
    });
}

void TelemetryPublisher::Stop(){
    running = false;
    awake_worker.notify_all();

    if (worker.joinable()){
        worker.join();
    }
}

void TelemetryPublisher::Publish(const TelemetrySnapshot& snapshot){
    {
        std::lock_guard<std::mutex> lock(mutex);
        latest_snapshot = snapshot;
    }

    awake_worker.notify_one();
}

void TelemetryPublisher::PublishMap(const TelemetryMap& map){
    {
        std::lock_guard<std::mutex> lock(mutex);
        latest_map = map;
        ++map_revision;
        map_pending = true;
    }

    awake_worker.notify_one();
}

void TelemetryPublisher::WorkerLoop(){
    while (running){
        std::optional<TelemetrySnapshot> current_snapshot;

        {
            std::unique_lock<std::mutex> lock(mutex);

            awake_worker.wait(lock, [this](){
                return !running || latest_snapshot.has_value() || map_pending;
            });

            if (!running){
                break;
            }

            if (latest_snapshot){
                current_snapshot = std::move(latest_snapshot);
                latest_snapshot.reset();
            }
        }

        if (!socket.IsConnected()){
            if (!socket.Connect("127.0.0.1", 7878)){
                std::unique_lock<std::mutex> lock(mutex);

                if (current_snapshot && !latest_snapshot){
                    latest_snapshot = std::move(current_snapshot);
                }

                awake_worker.wait_for(
                    lock,
                    std::chrono::milliseconds(500),
                    [this](){
                        return !running;
                    }
                );

                continue;
            }


            {
                std::lock_guard<std::mutex> lock(mutex);

                if (latest_map){
                    map_pending = true;
                }
            }
        }

        std::optional<TelemetryMap> current_map;
        std::uint64_t current_map_revision = 0;

        {
            std::lock_guard<std::mutex> lock(mutex);

            if (map_pending && latest_map){
                current_map = latest_map;
                current_map_revision = map_revision;
                map_pending = false;
            }
        }

        if (current_map){
            std::string message = SerializeTelemetryMap(*current_map);
            message += "\n";

            if (!socket.Send(message)){
                {
                    std::lock_guard<std::mutex> lock(mutex);

                    if (map_revision == current_map_revision){
                        map_pending = true;
                    }
                }

                std::unique_lock<std::mutex> lock(mutex);

                awake_worker.wait_for(
                    lock,
                    std::chrono::milliseconds(500),
                    [this](){
                        return !running;
                    }
                );

                continue;
            }
        }

        {
            std::lock_guard<std::mutex> lock(mutex);

            if (map_pending){
                if (current_snapshot && !latest_snapshot){
                    latest_snapshot = std::move(current_snapshot);
                }

                continue;
            }
        }

        if (current_snapshot){
            std::string message = SerializeTelemetrySnapshot(*current_snapshot);
            message += "\n";

            if (!socket.Send(message)){
                continue;
            }
        }
    }
}
