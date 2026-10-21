#include "TelemetrySocket.h"

#ifdef _WIN32
    //Windows
    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    //Mac/Linux
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif

TelemetrySocket::TelemetrySocket(){
    #ifdef _WIN32

    WSADATA data;
    WORD wVersionRequested = MAKEWORD(2, 2);
    int return_value = WSAStartup(wVersionRequested,&data);

    if (return_value == 0){
        socket_system_ready = true;
    }
#else
    socket_system_ready = true;
#endif
}
TelemetrySocket::~TelemetrySocket(){
    Disconnect();
    #ifdef _WIN32
        if (socket_system_ready){
            WSACleanup();
        }
    #endif
}

bool TelemetrySocket::Connect(const char* host, int port){
    return false;
}
void TelemetrySocket::Disconnect(){

}
bool TelemetrySocket::IsConnected() const{
    return false;
}