#include <iostream>
#include <string>
#include <cstdlib>
#include <cstring>
#include "thread_pool.h"
#include "cache.h"
#include "http_handler.h"

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    #define CLOSESOCKET closesocket
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
    #define SOCKET int
    #define INVALID_SOCKET -1
    #define CLOSESOCKET close
#endif

int main() {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed.\n";
        return 1;
    }
#endif

    // Read PORT from environment (required for Render/Koyeb) or default to 8080
    const char* env_port = std::getenv("PORT");
    int port = env_port ? std::atoi(env_port) : 8080;

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET) {
        std::cerr << "Failed to create socket.\n";
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Listens on 0.0.0.0
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "Bind failed on port " << port << "\n";
        CLOSESOCKET(server_fd);
        return 1;
    }

    if (listen(server_fd, 128) < 0) {
        std::cerr << "Listen failed.\n";
        CLOSESOCKET(server_fd);
        return 1;
    }

    // Initialize Thread Pool (4 worker threads) & LRU Cache (100 entries)
    ThreadPool pool(4);
    LRUCache cache(100);

    std::cout << "Multithreaded Web Server running on http://localhost:" << port << "\n";

    while (true) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        SOCKET client_socket = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);

        if (client_socket == INVALID_SOCKET) continue;

        // Assign connection to a worker thread in the pool
        pool.enqueue([client_socket, &cache]() {
            char buffer[4096] = {0};
            int bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
            if (bytes_read > 0) {
                std::string request(buffer, bytes_read);
                std::string response = handle_http_request(request, cache);
                send(client_socket, response.c_str(), response.size(), 0);
            }
            CLOSESOCKET(client_socket);
        });
    }

    CLOSESOCKET(server_fd);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}