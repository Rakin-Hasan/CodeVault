#pragma once

#include <cstddef>
#include <string>
#include <string_view>

constexpr size_t MAX_BUNDLE = 16 * 1024 * 1024;
constexpr size_t MAX_FIELD = 256;

void sendAll(int fd, const void *data, size_t size);

void recvAll(int fd, void *data, size_t size);

void sendFrame(int fd, std::string_view data);

std::string recvFrame(int fd, size_t limit = MAX_FIELD);