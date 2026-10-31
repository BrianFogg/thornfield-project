#include "ControlSocket.h"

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

ControlSocket::ControlSocket(){
    server_socket = invalid_handle;
    client_socket = invalid_handle;
}
ControlSocket::~ControlSocket(){
    Close();
}

bool ControlSocket::Open(int port){
    #ifdef _WIN32
        WSADATA data;
        WORD wVersionRequested = MAKEWORD(2, 2);
        int return_value = WSAStartup(wVersionRequested,&data);

        if (return_value != 0){return false;}
        winsock_initialized = true;
    #endif

    #ifdef _WIN32
        // Windows
        SOCKET result = socket(AF_INET, SOCK_STREAM, 0);
        if (result == INVALID_SOCKET) {
            Close();
            return false;
        }

        server_socket = result;
    #else
        // Mac/Linux
        int result = socket(AF_INET, SOCK_STREAM, 0);
        if (result == -1) {
            return false;
        }

    #ifdef __APPLE__
        int no_sigpipe = 1;
        if (setsockopt(
                result,
                SOL_SOCKET,
                SO_NOSIGPIPE,
                &no_sigpipe,
                sizeof(no_sigpipe)
            ) != 0) {
            close(result);
            return false;
        }
    #endif
        server_socket = result;
    #endif
        
    sockaddr_in ip_address = {0};
    ip_address.sin_family = AF_INET;
    ip_address.sin_port = htons(port);

    int sin_addr = inet_pton(
        ip_address.sin_family,
        "127.0.0.1",
        &ip_address.sin_addr
    );

    if (sin_addr != 1){Close();return false;}
    
    #ifdef _WIN32
        //Windows
        int bind_result = bind(
            static_cast<SOCKET>(server_socket),
            reinterpret_cast<sockaddr*>(&ip_address),
            sizeof(ip_address)
        );
    #else
        //Mac/Linux
        int bind_result = bind(
            static_cast<int>(server_socket),
            reinterpret_cast<sockaddr*>(&ip_address),
            sizeof(ip_address)
        );
    #endif
    
    if (bind_result != 0){Close();return false;}

    #ifdef _WIN32
        //Windows
        int listen_result = listen(
            static_cast<SOCKET>(server_socket),
            1
        );
    #else
        //Mac/Linux
        int listen_result = listen(
            static_cast<int>(server_socket),
            1
        );
    #endif

    if (listen_result != 0){Close();return false;}

    return true;
}


bool ControlSocket::AcceptClient(){
    if (server_socket  == invalid_handle){return false;}

    #ifdef _WIN32
        //Windows
        SOCKET accepted_socket = accept(
            static_cast<SOCKET>(server_socket),
            nullptr,
            nullptr
            );
        
        if (accepted_socket == INVALID_SOCKET){return false;}
        this->client_socket = accepted_socket;
    #else
        //Mac/Linux
        int accepted_socket = accept(
            static_cast<int>(server_socket),
            nullptr,
            nullptr
            );
        
        if (accepted_socket == -1){return false;}
        this->client_socket = accepted_socket;
    #endif

    return true;
}

bool ControlSocket::ReceiveLine(std::string& message){
    if (client_socket == invalid_handle){return false;}

    message.clear();
    char character;

    while (true){
        #ifdef _WIN32
            //Windows
            int receive_result = recv(
                static_cast<SOCKET>(client_socket),
                &character,
                1,
                0
            );
        #else
            //Mac/Linux
            int receive_result = recv(
                static_cast<int>(client_socket),
                &character,
                1,
                0
            );
        #endif

        if (receive_result <= 0){return false;}

        if (character == '\n'){return true;}

        message += character;
    }
}

bool ControlSocket::SendLine(const std::string& message){
    if (client_socket == invalid_handle){return false;}

    std::string outgoing_message = message + "\n";

    std::size_t total_sent = 0;

    while (total_sent < outgoing_message.size()){
        #ifdef _WIN32
            //Windows
            int send_result = send(
                static_cast<SOCKET>(client_socket),
                outgoing_message.data() + total_sent,
                static_cast<int>(outgoing_message.size() - total_sent),
                0
            );
        #else
            //Mac/Linux
            int send_result = send(
                static_cast<int>(client_socket),
                outgoing_message.data() + total_sent,
                outgoing_message.size() - total_sent,
                0
            );
        #endif

        if (send_result <= 0){return false;}

        total_sent += send_result;
    }

    return true;
}

void ControlSocket::CloseClient(){
    if (client_socket == invalid_handle){return;}

    #ifdef _WIN32
        //Windows
        closesocket(static_cast<SOCKET>(client_socket));
    #else
        //Mac/Linux
        close(static_cast<int>(client_socket));
    #endif

    client_socket = invalid_handle;
}
        
void ControlSocket::Close(){
    CloseClient();

    if (server_socket != invalid_handle){
        #ifdef _WIN32
            //Windows
            closesocket(static_cast<SOCKET>(server_socket));
        #else
            //Mac/Linux
            close(static_cast<int>(server_socket));
        #endif

        server_socket = invalid_handle;
    }

    #ifdef _WIN32
        if (winsock_initialized){
            WSACleanup();
            winsock_initialized = false;
        }
    #endif
}