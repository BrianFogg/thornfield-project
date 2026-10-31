#pragma once

#include <string>
#include <cstdint>

class ControlSocket {
    private:
        static constexpr std::uintptr_t invalid_handle = static_cast<std::uintptr_t>(-1);
        std::uintptr_t server_socket;
        std::uintptr_t client_socket;

        #ifdef _WIN32
            bool winsock_initialized = false;
        #endif

    public:
        ControlSocket();
        ~ControlSocket();

        bool Open(int port);
        bool AcceptClient();
        bool ReceiveLine(std::string& message);
        bool SendLine(const std::string& message);
        void CloseClient();
        void Close();
};