#include "hash.hpp"

#include <cstdint>
#include <sstream>
#include <iomanip>

std::string generateHash(const std::string& data)
{
    uint64_t hash = 14695981039346656037ULL;

    for (unsigned char character : data)
    {
        hash ^= character;
        hash *= 1099511628211ULL;
    }

    std::stringstream result;

    result << std::hex
           << std::setw(16)
           << std::setfill('0')
           << hash;

    return result.str();
}