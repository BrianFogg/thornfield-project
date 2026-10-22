#include "TelemetryPublisher.h"
#include "TelemetrySerializer.h"
#include <thread>
#include <utility>
#include <string>

TelemetryPublisher::~TelemetryPublisher(){
    Stop();
}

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
    {
        std::lock_guard<std::mutex> lock(mutex);
        latest_snapshot = snapshot;
    }
    awake_worker.notify_one();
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

        if (!socket.IsConnected()){
            if(!socket.Connect("127.0.0.1", 7878)){
                continue;
            }
        }

        std::string message = SerializeTelemetrySnapshot(current_snapshot);
        message+="\n";
        socket.Send(message);
    }
}
