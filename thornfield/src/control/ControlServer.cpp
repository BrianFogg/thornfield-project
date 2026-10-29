#include "ControlServer.h"

ControlServer::~ControlServer(){
    Stop();
}

void ControlServer::Start(){
    if (running){return;}

    running = true;
    worker = std::thread([this]() {
        
    });
}

void ControlServer::Stop(){
    running = false;
    awake_worker.notify_all();

    if (worker.joinable()) {
        worker.join();
    }
}

bool ControlServer::IsRunning() const{
    return running;
}

bool ControlServer::TryPopRequest(ControlRequest& request){
    std::lock_guard<std::mutex> lock(mutex);

    if (request_queue.empty()){
        return false;
    }

    request = request_queue.front();
    request_queue.pop();

    return true;
}

void ControlServer::SubmitResponse(const ControlResponse& response){
    {
        std::lock_guard<std::mutex> lock(mutex);
        response_queue.push(response);
    }

    awake_worker.notify_one();
}