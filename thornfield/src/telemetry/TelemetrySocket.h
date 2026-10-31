#pragma once

#include <cstdint>
#include <string>

class TelemetrySocket {
    private:
        static constexpr std::uintptr_t invalid_handle = static_cast<std::uintptr_t>(-1);
        std::uintptr_t native_handle = invalid_handle;
        bool connected = false;
        bool socket_system_ready = false;

    public:
        TelemetrySocket();
        ~TelemetrySocket();

        bool Connect(const char* host, int port);
        void Disconnect();
        bool IsConnected() const {return connected;}
        bool Send(const std::string& message);
};