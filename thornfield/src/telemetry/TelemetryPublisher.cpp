#include "TelemetryPublisher.h"
#include <thread>
#include <utility>

void TelemetryPublisher::Start(){
    if (running){return;}

    running = true;
    worker = std::thread([this]() {
        WorkerLoop();
    });
}

void TelemetryPublisher::Stop(){
    running = false;
    awake_worker.notify_all();

    if (worker.joinable()) {
        worker.join();
    }
}

void TelemetryPublisher::Publish(const TelemetrySnapshot& snapshot){

}

void TelemetryPublisher::WorkerLoop() {
    while (running) {
        std::unique_lock<std::mutex> lock(mutex);

        awake_worker.wait(lock, [this]() {
            return !running || latest_snapshot.has_value();
        });

        if (!running) {
            break;
        }

        TelemetrySnapshot current_snapshot = std::move(*latest_snapshot);
        latest_snapshot.reset();
        lock.unlock();
        
    }
}
