#include "wire.hpp"

#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstdint>
#include <cerrno>
#include <stdexcept>

using namespace std;

void sendAll(int fd, const void *data, size_t size)
{

    auto p = static_cast<const char *>(data);

    while (size > 0)
    {

        ssize_t n = send(fd, p, size, MSG_NOSIGNAL);

        if (n < 0 && errno == EINTR)
            continue;

        if (n <= 0)
            throw runtime_error("Send failed");

        p += n;
        size -= n;
    }
}

void recvAll(int fd, void *data, size_t size)
{

    auto p = static_cast<char *>(data);

    while (size > 0)
    {

        ssize_t n = recv(fd, p, size, 0);

        if (n < 0 && errno == EINTR)
            continue;

        if (n == 0)
            throw runtime_error("Peer disconnected");

        if (n < 0)
            throw runtime_error("Receive failed or timed out");

        p += n;
        size -= n;
    }
}

void sendFrame(int fd, string_view data)
{

    if (data.size() > MAX_BUNDLE)
        throw runtime_error("Message too large");

    uint32_t size = htonl(
        static_cast<uint32_t>(data.size()));

    sendAll(fd, &size, sizeof(size));

    sendAll(fd, data.data(), data.size());
}

string recvFrame(int fd, size_t limit)
{

    uint32_t size;

    recvAll(fd, &size, sizeof(size));

    size = ntohl(size);

    if (size > limit || size > MAX_BUNDLE)
        throw runtime_error("Message too large");

    string data(size, '\0');

    recvAll(fd, data.data(), data.size());

    return data;
}