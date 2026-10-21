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

    if (!socket_system_ready){return false;}
    Disconnect();

    #ifdef _WIN32
        //Windows
        SOCKET result = socket(AF_INET, SOCK_STREAM, 0);
        if (result == INVALID_SOCKET){return false;}
        native_handle = result;
    #else
        //Mac/Linux
        int result = socket(AF_INET, SOCK_STREAM, 0);
        if (result == -1){return false;}
        native_handle = result;
    #endif
        
    sockaddr_in ip_address = {0};
    ip_address.sin_family = AF_INET;
    ip_address.sin_port = htons(port);

    int sin_addr = inet_pton(ip_address.sin_family, host,&ip_address.sin_addr);
    if (sin_addr != 1){
        Disconnect();
        return false;
        }
    
    #ifdef _WIN32
        //Windows
        int connect_result = connect(
            static_cast<SOCKET>(native_handle),
            reinterpret_cast<sockaddr*>(&ip_address),
            sizeof(ip_address)
        );
    #else
        //Mac/Linux
        int connect_result = connect(
            static_cast<int>(native_handle),
            reinterpret_cast<sockaddr*>(&ip_address),
            sizeof(ip_address)
        );
    #endif
    
    if (connect_result != 0){
        Disconnect();
        return false;
    }
    connected = true;
    return true;
}
void TelemetrySocket::Disconnect(){
    if (native_handle == invalid_handle){return;}

    #ifdef _WIN32
        //Windows
        closesocket(static_cast<SOCKET>(native_handle));
    #else
        //Mac/Linux
        close(static_cast<int>(native_handle));
    #endif

    native_handle = invalid_handle;
    connected = false;

}