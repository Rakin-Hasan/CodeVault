#include "hash.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    // SHA-256 initial hash values
    const std::array<std::uint32_t, 8> initialHashValues =
    {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };

    // SHA-256 round constants
    const std::array<std::uint32_t, 64> roundConstants =
    {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
        0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
        0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
        0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
        0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
        0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
        0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
        0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
        0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
        0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
        0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
        0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
        0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
        0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
    };

    // Rotate a 32-bit value to the right.
    std::uint32_t rotateRight(std::uint32_t value, std::uint32_t bits)
    {
        return (value >> bits) | (value << (32 - bits));
    }

    // SHA-256 small sigma functions
    std::uint32_t smallSigma0(std::uint32_t value)
    {
        return rotateRight(value, 7) ^ rotateRight(value, 18) ^ (value >> 3);
    }

    std::uint32_t smallSigma1(std::uint32_t value)
    {
        return rotateRight(value, 17) ^ rotateRight(value, 19) ^ (value >> 10);
    }

    // SHA-256 big sigma functions
    std::uint32_t bigSigma0(std::uint32_t value)
    {
        return rotateRight(value, 2) ^ rotateRight(value, 13) ^ rotateRight(value, 22);
    }

    std::uint32_t bigSigma1(std::uint32_t value)
    {
        return rotateRight(value, 6) ^ rotateRight(value, 11) ^ rotateRight(value, 25);
    }

    // SHA-256 choice function
    std::uint32_t choice( std::uint32_t x, std::uint32_t y, std::uint32_t z)
    {
        return (x & y) ^ (~x & z);
    }

    // SHA-256 majority function
    std::uint32_t majority(std::uint32_t x, std::uint32_t y, std::uint32_t z)
    {
        return (x & y) ^ (x & z) ^ (y & z);
    }

    // Expand a 512-bit block into 64 message schedule words.
    std::array<std::uint32_t, 64> createMessageSchedule(const std::array<std::uint32_t, 16>& block)
    {
        std::array<std::uint32_t, 64> schedule{};

        for(std::size_t i = 0; i < 16; i++)
        {
            schedule[i] = block[i];
        }

        for(std::size_t i = 16; i < 64; i++)
        {
            schedule[i] = smallSigma1(schedule[i - 2]) + schedule[i - 7] + smallSigma0(schedule[i - 15]) + schedule[i - 16];
        }

        return schedule;
    }

    // Parse a 512-bit block into sixteen 32-bit words.
    std::array<std::uint32_t, 16> parseBlock( const std::vector<std::uint8_t>& message, std::size_t offset)
    {
        std::array<std::uint32_t, 16> block{};

        for(std::size_t i = 0; i < 16; i++)
        {
            std::size_t index = offset + i * 4;

            block[i] = (static_cast<std::uint32_t>(message[index]) << 24) | (static_cast<std::uint32_t>(message[index + 1]) << 16) | (static_cast<std::uint32_t>(message[index + 2]) << 8) | static_cast<std::uint32_t>(message[index + 3]);
        }

        return block;
    }

    // Perform the SHA-256 compression function on one block.
    void compressBlock( std::array<std::uint32_t, 8>& hashValues, const std::array<std::uint32_t, 64>& schedule)
    {
        std::uint32_t a = hashValues[0];
        std::uint32_t b = hashValues[1];
        std::uint32_t c = hashValues[2];
        std::uint32_t d = hashValues[3];
        std::uint32_t e = hashValues[4];
        std::uint32_t f = hashValues[5];
        std::uint32_t g = hashValues[6];
        std::uint32_t h = hashValues[7];

        for(std::size_t i = 0; i < 64; i++)
        {
            std::uint32_t temp1 = h + bigSigma1(e) + choice(e, f, g) + roundConstants[i] + schedule[i];

            std::uint32_t temp2 = bigSigma0(a) + majority(a, b, c);

            h = g;
            g = f;
            f = e;
            e = d + temp1;
            d = c;
            c = b;
            b = a;
            a = temp1 + temp2;
        }

        hashValues[0] += a;
        hashValues[1] += b;
        hashValues[2] += c;
        hashValues[3] += d;
        hashValues[4] += e;
        hashValues[5] += f;
        hashValues[6] += g;
        hashValues[7] += h;
    }

    // Apply SHA-256 message padding.
    std::vector<std::uint8_t> padMessage(const std::string& data)
    {
        std::vector<std::uint8_t> message;

        for(char character : data)
        {
            message.push_back(static_cast<std::uint8_t>(static_cast<unsigned char>(character)));
        }

        std::uint64_t bitLength = static_cast<std::uint64_t>(data.size()) * 8;

        // Append one bit followed by seven zero bits.
        message.push_back(0x80);

        // Pad until the block has 56 bytes.
        while(message.size() % 64 != 56)
        {
            message.push_back(0x00);
        }

        // Append the original message length as a 64-bit big-endian value.
        for(int i = 7; i >= 0; i--)
        {
            message.push_back(static_cast<std::uint8_t>(bitLength >> (i * 8)));
        }

        return message;
    }
}

// Generate the SHA-256 hash of the supplied data.
std::string generateHash(const std::string& data)
{
    std::array<std::uint32_t, 8> hashValues = initialHashValues;

    std::vector<std::uint8_t> message = padMessage(data);

    // Process the message in 512-bit (64-byte) blocks.
    for(std::size_t offset = 0; offset < message.size(); offset += 64)
    {
        std::array<std::uint32_t, 16> block = parseBlock(message, offset);

        std::array<std::uint32_t, 64> schedule = createMessageSchedule(block);

        compressBlock(hashValues, schedule);
    }

    // Convert the eight 32-bit hash values into a 64-character hex string.
    std::stringstream hashStream;

    for(std::uint32_t value : hashValues)
    {
        hashStream << std::hex << std::setw(8) << std::setfill('0') << value;
    }

    return hashStream.str();
}
