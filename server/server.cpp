#include "server.h"
#include <iostream>
#include <string>
#include <thread>
#include <winsock2.h>


#pragma comment(lib, "ws2_32.lib")

void startServer() {

    WSADATA wsaData;
    SOCKET s, new_socket;
    struct sockaddr_in server, client;
    int c;

    // Initialize Winsock
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    s = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8888);

    bind(s, (struct sockaddr*)&server, sizeof(server));
    listen(s, 3);

    std::cout << "Server started on http://localhost:8888" << std::endl;
    c = sizeof(struct sockaddr_in);


    c = sizeof(struct sockaddr_in);
    while ((new_socket = accept(s, (struct sockaddr*)&client, &c)) != INVALID_SOCKET) {
        char buffer[1024] = {0};
        recv(new_socket, buffer, 1024, 0);

        std::string httpResponse = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello from C++ Server!";
        send(new_socket, httpResponse.c_str(), httpResponse.size(), 0); 


    }
}

