#include "net.hpp"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cerrno>
#include <stdexcept>

Socket::~Socket() {
    if (fd >= 0)
        close(fd);
}

static Socket makeSocket() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd < 0)
        throw std::runtime_error("socket failed");

    return Socket(fd);
}

static sockaddr_in address(
    const std::string& ip,
    uint16_t port
) {
    sockaddr_in a{};

    a.sin_family = AF_INET;
    a.sin_port = htons(port);

    if (inet_pton(AF_INET, ip.c_str(), &a.sin_addr) != 1)
        throw std::runtime_error("invalid IPv4 address");

    return a;
}

static void setTimeout(int fd) {
    timeval t{10, 0};

    if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO,
                   &t, sizeof(t)) < 0 ||
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO,
                   &t, sizeof(t)) < 0) {

        throw std::runtime_error("setsockopt timeout failed");
    }
}

Socket connectTo(const std::string& ip, uint16_t port) {
    auto s = makeSocket();
    auto a = address(ip, port);

    if (connect(s.get(),
                reinterpret_cast<sockaddr*>(&a),
                sizeof(a)) < 0) {

        throw std::runtime_error("connect failed");
    }

    setTimeout(s.get());

    return s;
}

Socket listenOn(const std::string& ip, uint16_t port) {
    auto s = makeSocket();

    int yes = 1;

    if (setsockopt(s.get(), SOL_SOCKET, SO_REUSEADDR,
                   &yes, sizeof(yes)) < 0) {

        throw std::runtime_error("setsockopt failed");
    }

    auto a = address(ip, port);

    if (bind(s.get(),
             reinterpret_cast<sockaddr*>(&a),
             sizeof(a)) < 0 ||
        listen(s.get(), 8) < 0) {

        throw std::runtime_error("bind/listen failed");
    }

    return s;
}

Socket acceptClient(int listener) {
    int fd;

    do {
        fd = accept(listener, nullptr, nullptr);

    } while (fd < 0 && errno == EINTR);

    if (fd < 0)
        throw std::runtime_error("accept failed");

    Socket s(fd);

    setTimeout(fd);

    return s;
}