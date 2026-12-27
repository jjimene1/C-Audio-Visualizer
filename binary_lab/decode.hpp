#pragma once

#include <cstdint>
#include <span>
#include <stdexcept>

using Bytes2 = std::span<const std::uint8_t, 2>;
using Bytes4 = std::span<const std::uint8_t, 4>;

// 1. Assemble an unsigned 16-bit little-endian integer.
[[nodiscard]] inline std::uint16_t readU16LE(Bytes2 bytes)
{
    (void)bytes;
    throw std::logic_error("Implement readU16LE");
}

// 2. Assemble an unsigned 32-bit little-endian integer.
[[nodiscard]] inline std::uint32_t readU32LE(Bytes4 bytes)
{
    (void)bytes;
    throw std::logic_error("Implement readU32LE");
}

// 3. Decode a signed, two's-complement little-endian PCM16 sample.
// Map -32768 to -1.0f, zero to 0.0f, and +32767 to 32767/32768.
[[nodiscard]] inline float decodePCM16(Bytes2 bytes)
{
    (void)bytes;
    throw std::logic_error("Implement decodePCM16");
}
