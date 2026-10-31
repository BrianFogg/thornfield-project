#pragma once

#include <thread>
#include <atomic>
#include <mutex>
#include <queue>
#include <condition_variable>

#include "ControlMessages.h"
#include "ControlSocket.h"

class ControlServer {
    private:
        std::thread worker;
        std::mutex mutex;
        std::atomic<bool> running{false};
        std::condition_variable awake_worker;

        std::queue<ControlRequest>  request_queue;
        std::queue<ControlResponse>  response_queue;

        ControlSocket control_socket;

    public:
        ControlServer() = default;
        ~ControlServer();

        void Start();
        void Stop();
        bool IsRunning() const;

        bool TryPopRequest(ControlRequest& request);
        void SubmitResponse(const ControlResponse& response);
};