#pragma once

#include <cstdint>
#include <string>

class Socket
{
    int fd;

public:
    explicit Socket(int n) : fd(n) {}

    ~Socket();

    Socket(const Socket &) = delete;
    Socket &operator=(const Socket &) = delete;

    Socket(Socket &&other) noexcept : fd(other.fd)
    {
        other.fd = -1;
    }

    int get() const
    {
        return fd;
    }
};

Socket connectTo(const std::string &ip, uint16_t port);

Socket listenOn(const std::string &ip, uint16_t port);

Socket acceptClient(int listener);