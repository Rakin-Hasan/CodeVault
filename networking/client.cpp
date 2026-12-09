#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdio>
#include <iostream>

int main() {
    int connection = socket(AF_INET, SOCK_STREAM, 0);
    if (connection == -1) {
        std::perror("socket");
        return 1;
    }

    // Describe the server we want to reach.
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(43114);
    server.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (connect(connection, reinterpret_cast<sockaddr*>(&server),
                sizeof(server)) == -1) {
        std::perror("connect");
        close(connection);
        return 1;
    }

    std::cout << "Connected to the CodeVault server!" << std::endl;

    close(connection);
    return 0;
}