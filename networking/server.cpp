#include <arpa/inet.h>   // htons, htonl, sockaddr_in
#include <sys/socket.h>  // socket, bind, listen, accept
#include <unistd.h>      // close
#include <cstdio>        // std::perror
#include <iostream>

int main() {
    // Ask Linux for an IPv4 TCP socket.
    int listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener == -1) {
        std::perror("socket");
        return 1;
    }

    // Choose where clients can reach this program.
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(43114);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Reserve the address and port for this socket.
    if (bind(listener, reinterpret_cast<sockaddr*>(&address),
             sizeof(address)) == -1) {
        std::perror("bind");
        close(listener);
        return 1;
    }

    // Allow incoming connection requests to queue up.
    if (listen(listener, 5) == -1) {
        std::perror("listen");
        close(listener);
        return 1;
    }

    std::cout << "Waiting on 127.0.0.1:43114..." << std::endl;

    // Wait here until a client connects.
    int client = accept(listener, nullptr, nullptr);
    if (client == -1) {
        std::perror("accept");
        close(listener);
        return 1;
    }

    std::cout << "A CodeVault client connected!" << std::endl;

    close(client);
    close(listener);
    return 0;
}