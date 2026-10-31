#include "ControlServer.h"
#include "ControlSerializer.h"

#include <exception>

ControlServer::~ControlServer(){
    Stop();
}

void ControlServer::Start(){
    if (running){return;}

    running = true;

    worker = std::thread([this]() {
        running = control_socket.Open(7879);

        if (!running){return;}

        while (running){
            bool client_accepted = control_socket.AcceptClient();

            if (!client_accepted){
                if (!running){break;}
                continue;
            }

            while (running){
                std::string message;

                bool message_received = control_socket.ReceiveLine(message);

                if (!message_received){break;}

                try{
                    ControlRequest request = ParseControlRequest(message);

                    {
                        std::lock_guard<std::mutex> lock(mutex);
                        request_queue.push(request);
                    }

                    ControlResponse response;

                    {
                        std::unique_lock<std::mutex> lock(mutex);

                        awake_worker.wait(
                            lock,
                            [this](){
                                return !running || !response_queue.empty();
                            }
                        );

                        if (!running){break;}

                        response = response_queue.front();
                        response_queue.pop();
                    }

                    std::string response_message = SerializeControlResponse(response);
                    bool response_sent = control_socket.SendLine(response_message);

                    if (!response_sent){break;}
                }
                catch (const std::exception& error){
                    ControlResponse response;

                    response.type = ControlResponseType::Error;
                    response.error_message = error.what();

                    std::string response_message = SerializeControlResponse(response);
                    control_socket.SendLine(response_message);
                    break;
                }
            }
            control_socket.CloseClient();
        }
        control_socket.Close();
    });
}

void ControlServer::Stop(){
    running = false;

    control_socket.Close();
    awake_worker.notify_all();

    if (worker.joinable()){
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